#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSqlQuery>
#include <QMessageBox>
#include <QChart>
#include <QChartView>
#include <QPieSeries>
#include <QPieSlice>
#include <QFileDialog>
#include <QFileInfo>
#include <QTextDocument>
#include <QTextStream>
#include <QPrinter>
#include "twiliomanager.h"

using namespace QtCharts;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
//lors ddu l'exuction
    remplir_comboBox_client();
    remplir_comboBox_livreur();

    ui->login_mdp->setEchoMode(QLineEdit::Password);

    ui->tableView_client->setModel(c.afficher());

    QRegularExpression charRegex("[a-zA-Z]*");
    QRegularExpressionValidator* charValidator = new QRegularExpressionValidator(charRegex, this);
    ui->nom_client->setValidator(charValidator);
    ui->prenom_client->setValidator(charValidator);
    ui->nom_client_mod->setValidator(charValidator);
    ui->prenom_client_mod->setValidator(charValidator);

    QIntValidator *intValidator = new QIntValidator(0, 100000000, this); // Only allows integers from 0 to 100000
    ui->telephone_client->setValidator(intValidator);
    ui->telephone_client_mod->setValidator(intValidator);
    ui->prix_commande->setValidator(intValidator);
    ui->prix_commande_mod->setValidator(intValidator);

    ui->gestion_client->hide();
    ui->gestion_commande->hide();
    ui->gestion_commande_calendrier->hide();
    ui->login->show();



    ui->tableView_commande->setModel(co.afficher());



    stat_commande();
    stat_client();



    //calendrier

     QCalendarWidget* calendarWidget = ui->calendarWidget;

     // Clear existing date text formats
     calendarWidget->setDateTextFormat(QDate(), QTextCharFormat());

     QList<QDate> datesList = co.getDatesFromDatabase();

     for (const QDate& targetDate : datesList)
     {
         QTextCharFormat format = calendarWidget->dateTextFormat(targetDate);
         format.setForeground(QColor(144, 238, 144));
         calendarWidget->setDateTextFormat(targetDate, format);
     }


}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_login_2_clicked()
{
    QString email = ui->login_email->text();
    QString password = ui->login_mdp->text();

    if (c.validateEmail(email)) {
        if (c.checkPassword(email, password)) {
                  ui->login->hide();
                  ui->gestion_client->hide();
                  ui->gestion_commande_calendrier->hide();
                  ui->gestion_commande->show();

                  role=c.GetRoleByEmailAndMdp(email,password);
                  ui->login_email->clear();
                    ui->login_mdp->clear();

        } else {
             QMessageBox::critical(this, "Error","Incorrect password");
        }
    } else {
        QMessageBox::critical(this, "Error","Incorrect email");
    }


}

void MainWindow::remplir_comboBox_client()
{
    ui->client_commande->clear();
    ui->client_commande_mod->clear();

  QSqlQuery query;
query.prepare("SELECT prenom || ' ' || nom AS FullName FROM CLIENTS");
if(query.exec())
{
    while(query.next())
    {
        QString FullName=query.value(0).toString();
        ui->client_commande->addItem(FullName);
        ui->client_commande_mod->addItem(FullName);

    }
}

}


void MainWindow::remplir_comboBox_livreur()
{
    ui->livreur_commande->clear();
    ui->livreur_commande_mod->clear();
    QSqlQuery query;
    query.prepare("SELECT prenom || ' ' || nom AS FullName FROM LIVREURS");//aymen dhieb

    if(!query.exec())
    {
        return;
    }

    while(query.next())
    {
        QString FullName = query.value(0).toString();
        ui->livreur_commande->addItem(FullName);
        ui->livreur_commande_mod->addItem(FullName);
    }
}

void MainWindow::on_bt_commande_go_to_client_clicked()
{
    ui->login->hide();
    ui->gestion_commande->hide();
    ui->gestion_commande_calendrier->hide();
    ui->gestion_client->show();

}

void MainWindow::on_bt_client_go_to_commande_clicked()
{
    ui->login->hide();
    ui->gestion_client->hide();
    ui->gestion_commande_calendrier->hide();
    ui->gestion_commande->show();
}

void MainWindow::on_logout_client_clicked()
{
    ui->gestion_client->hide();
    ui->gestion_commande->hide();
    ui->gestion_commande_calendrier->hide();
    ui->login->show();

}

void MainWindow::on_logout_commande_clicked()
{
    ui->gestion_client->hide();
    ui->gestion_commande->hide();
    ui->gestion_commande_calendrier->hide();
    ui->login->show();
}



void MainWindow::on_bt_ajouter_client_clicked()
{
//Etape 1:Récupération des données d'apres ui !!!!
    QString nom=ui->nom_client->text();
    QString prenom=ui->prenom_client->text();
    QString email=ui->email_client->text();
    QString telephone=ui->telephone_client->text();
    QString delegation=ui->delegation_client->text();
    QString gouvernorat=ui->gouvernorat_client->text();
    QDate naissance=ui->naissance_client->date();
    QString sexe=ui->sexe_client->currentText();
    QString adresse=ui->adresse_client->text();




//Etape 2:Controle de saisie !!!!
    if(nom==""||prenom==""||email==""||telephone==""||delegation==""||gouvernorat=="")
    {
        QMessageBox::warning(nullptr, QObject::tr(""),
                    QObject::tr("Tu dois remplir tous les champs."), QMessageBox::Cancel);
        return;
    }


    QRegularExpression emailRegex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");//aa@aa.aa
    // Check if the email is valid
    if (!emailRegex.match(email).hasMatch()) {
        QMessageBox::critical(nullptr, QObject::tr(""),
                              QObject::tr("L'adresse email est invalide"), QMessageBox::Cancel);
        return;
    }
if(telephone.length()!=8)
{
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Le numero de telephone doit etre 8 chiffre !"), QMessageBox::Cancel);
    return;
}

//Etape 3:Appel du fonction ajout !
clients c( nom, prenom, email, telephone, adresse, naissance, gouvernorat, delegation, "CLIENT", sexe);
bool test=c.ajouter();
//Etape 4:Affichage du message !!  avec succées ou échoué !
if(test)
{
    QMessageBox::information(nullptr, QObject::tr(""),
                          QObject::tr("Ajout avec succées"), QMessageBox::Cancel);
    ui->tableView_client->setModel(c.afficher());

    ui->nom_client->clear();
    ui->prenom_client->clear();
    ui->telephone_client->clear();
    ui->email_client->clear();
    ui->adresse_client->clear();
    ui->delegation_client->clear();
    ui->gouvernorat_client->clear();
    ui->naissance_client->clear();
    ui->sexe_client->setCurrentIndex(0);
    ui->id_client->clear();

    stat_client();

}
else
{
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Ajout échoué "), QMessageBox::Cancel);
}
}

void MainWindow::on_bt_modifier_client_clicked()
{
    //Etape 1:Récupération des données d'apres ui !!!!
        QString nom=ui->nom_client_mod->text();
        QString prenom=ui->prenom_client_mod->text();
        QString email=ui->email_client_mod->text();
        QString telephone=ui->telephone_client_mod->text();
        QString delegation=ui->delegation_client_mod->text();
        QString gouvernorat=ui->gouvernorat_client_mod->text();
        QDate naissance=ui->naissance_client_mod->date();
        QString sexe=ui->sexe_client_mod->currentText();
        QString adresse=ui->adresse_client_mod->text();
        int id_client=ui->id_client->text().toInt();
        //Etape 2:Controle de saisie !!!!
            if(nom==""||prenom==""||email==""||telephone==""||delegation==""||gouvernorat=="")
            {
                QMessageBox::warning(nullptr, QObject::tr(""),
                            QObject::tr("Tu dois remplir tous les champs."), QMessageBox::Cancel);
                return;
            }


            QRegularExpression emailRegex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");//aa@aa.aa
            // Check if the email is valid
            if (!emailRegex.match(email).hasMatch()) {
                QMessageBox::critical(nullptr, QObject::tr(""),
                                      QObject::tr("L'adresse email est invalide"), QMessageBox::Cancel);
                return;
            }
        if(telephone.length()!=8)
        {
            QMessageBox::critical(nullptr, QObject::tr(""),
                                  QObject::tr("Le numero de telephone doit etre 8 chiffre !"), QMessageBox::Cancel);
            return;
        }

                if(id_client==0 )
                {
                    QMessageBox::critical(nullptr, QObject::tr(""),
                                          QObject::tr("Tu dois choisir une ligne d'apres le tableau !"), QMessageBox::Cancel);
                    return;
                }
                if(!c.idExists(id_client))
                {
                    QMessageBox::critical(nullptr, QObject::tr(""),
                                          QObject::tr("Le id n'existe pas !"), QMessageBox::Cancel);
                    return;
                }


                //Etape 3:Appel du fonction modifier !
                clients c(id_client, nom, prenom, email, telephone, adresse, naissance, gouvernorat, delegation, "CLIENT", sexe);
                bool test=c.modifier();
                //Etape 4:Affichage du message !!  avec succées ou échoué !
                if(test)
                {
                    QMessageBox::information(nullptr, QObject::tr(""),
                                          QObject::tr("Modification avec succées"), QMessageBox::Cancel);
                    ui->tableView_client->setModel(c.afficher());

                    ui->nom_client_mod->clear();
                    ui->prenom_client_mod->clear();
                    ui->telephone_client_mod->clear();
                    ui->email_client_mod->clear();
                    ui->adresse_client_mod->clear();
                    ui->delegation_client_mod->clear();
                    ui->gouvernorat_client_mod->clear();
                    ui->naissance_client_mod->clear();
                    ui->sexe_client_mod->setCurrentIndex(0);
                    ui->id_client->clear();
                    stat_client();


                }
                else
                {
                    QMessageBox::critical(nullptr, QObject::tr(""),
                                          QObject::tr("Modification échoué "), QMessageBox::Cancel);
                }
}

void MainWindow::on_bt_supprimer_client_clicked()
{
    int id_client=ui->id_client->text().toInt();
    if(!c.idExists(id_client))
    {
        QMessageBox::critical(nullptr, QObject::tr(""),
                              QObject::tr("Le id n'existe pas "), QMessageBox::Cancel);
    }
    else
    {
        bool test=c.supprimer(id_client);
        if(test)
        {
            QMessageBox::information(nullptr, QObject::tr(""),
                                  QObject::tr("Suppression avec succées"), QMessageBox::Cancel);
            ui->tableView_client->setModel(c.afficher());

            ui->nom_client_mod->clear();
            ui->prenom_client_mod->clear();
            ui->telephone_client_mod->clear();
            ui->email_client_mod->clear();
            ui->adresse_client_mod->clear();
            ui->delegation_client_mod->clear();
            ui->gouvernorat_client_mod->clear();
            ui->naissance_client_mod->clear();
            ui->sexe_client_mod->setCurrentIndex(0);
            ui->id_client->clear();
            stat_client();

        }
        else
        {
            QMessageBox::critical(nullptr, QObject::tr(""),
                                  QObject::tr("Suppression échoué "), QMessageBox::Cancel);
        }
    }
}

void MainWindow::on_tableView_client_clicked(const QModelIndex &index)
{
    //etape1: numero du ligne ! clicked !
    QAbstractItemModel* model = ui->tableView_client->model();

        int row = index.row();
    //etape2:  table du format matrice , recuperation du donne
        QString id_client = model->data(model->index(row, 0)).toString();
        QString nom = model->data(model->index(row, 1)).toString();
        QString prenom = model->data(model->index(row, 2)).toString();
        QString email = model->data(model->index(row, 3)).toString();
        QString  telephone= model->data(model->index(row, 4)).toString();
        QString adresse = model->data(model->index(row, 5)).toString();
        QDate naissance = model->data(model->index(row, 6)).toDate();
        QString gouvernorat = model->data(model->index(row, 7)).toString();
        QString delegation = model->data(model->index(row, 8)).toString();
        QString role = model->data(model->index(row, 9)).toString();
        QString sexe = model->data(model->index(row, 10)).toString();

        //etape3: insertion dans ui  ( lineEdit , comboBox)

        ui->id_client->setText(id_client);
        ui->nom_client_mod->setText(nom);
        ui->prenom_client_mod->setText(prenom);
        ui->email_client_mod->setText(email);
        ui->telephone_client_mod->setText(telephone);
        ui->adresse_client_mod->setText(adresse);
        ui->gouvernorat_client_mod->setText(gouvernorat);
        ui->delegation_client_mod->setText(delegation);
        ui->naissance_client_mod->setDate(naissance);
        ui->sexe_client_mod->setCurrentText(sexe);


}

void MainWindow::on_bt_chercher_client_clicked()
{
    QString choix=ui->choix_chercher_client->currentText();
    QString text=ui->text_chercher_client->text();
    ui->tableView_client->setModel(c.chercher(choix,text));

}

void MainWindow::on_bt_tri_client_clicked()
{
    QString choix=ui->choix_tri_client->currentText();
    QString ordre=ui->ordre_tri_client->currentText();
    ui->tableView_client->setModel(c.tri(choix,ordre));
}

void MainWindow::on_bt_chercher_commande_clicked()
{
    QString choix=ui->choix_chercher_commande->currentText();
    QString text=ui->text_chercher_commande->text();
    ui->tableView_commande->setModel(co.chercher(choix,text));
}

void MainWindow::on_bt_tri_commande_clicked()
{

    QString choix=ui->choix_tri_commande->currentText();
    QString ordre=ui->ordre_tri_commande->currentText();
    ui->tableView_commande->setModel(co.tri(choix,ordre));
}

void MainWindow::on_bt_refresh_commande_clicked()
{
    ui->tableView_commande->setModel(co.afficher());
    ui->text_chercher_commande->clear();
    ui->choix_tri_commande->setCurrentIndex(0);
    ui->choix_chercher_commande->setCurrentIndex(0);

}

void MainWindow::on_bt_refresh_client_clicked()
{
    ui->tableView_client->setModel(c.afficher());
    ui->text_chercher_client->clear();
    ui->choix_tri_client->setCurrentIndex(0);
    ui->choix_chercher_client->setCurrentIndex(0);

}

void MainWindow::on_bt_ajouter_commande_clicked()
{
   QString Client_FullName=ui->client_commande->currentText();
    QString Livreur_FullName=ui->livreur_commande->currentText();
QString nom_produit=ui->nom_commande->text();
QString type_produit=ui->type_commande->text();
int prix=ui->prix_commande->text().toInt();

if(nom_produit==""||type_produit==""||prix==0)
{
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Tu dois remplir tous les champs"), QMessageBox::Cancel);
    return;

}

int id_client=c.chercherIdClientByFullName( Client_FullName);
int id_livreur=c.chercherIdLivreurByFullName( Livreur_FullName);

commandes co( id_client, id_livreur, QDate::currentDate(), "En attente",nom_produit,type_produit,prix);
bool test=co.ajouter();

if(test)
{
    QMessageBox::information(nullptr, QObject::tr(""),
                          QObject::tr("Ajout avec succées"), QMessageBox::Cancel);
    ui->tableView_commande->setModel(co.afficher());

    ui->nom_commande->clear();
    ui->type_commande->clear();
    ui->prix_commande->clear();

    stat_commande();

    //calendrier

     QCalendarWidget* calendarWidget = ui->calendarWidget;

     // Clear existing date text formats
     calendarWidget->setDateTextFormat(QDate(), QTextCharFormat());

     QList<QDate> datesList = co.getDatesFromDatabase();

     for (const QDate& targetDate : datesList)
     {
         QTextCharFormat format = calendarWidget->dateTextFormat(targetDate);
         format.setForeground(QColor(144, 238, 144));
         calendarWidget->setDateTextFormat(targetDate, format);
     }
}
else
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                          QObject::tr("Ajout échoué"), QMessageBox::Cancel);
}
}

void MainWindow::on_bt_modifier_commande_clicked()
{
   QString Client_FullName=ui->client_commande_mod->currentText();
    QString Livreur_FullName=ui->livreur_commande_mod->currentText();
QString nom_produit=ui->nom_commande_mod->text();
QString type_produit=ui->type_commande_mod->text();
int prix=ui->prix_commande_mod->text().toInt();
int id_commande=ui->id_commande->text().toInt();

if(nom_produit==""||type_produit==""||prix==0)
{
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Tu dois remplir tous les champs"), QMessageBox::Cancel);
    return;

}
if(id_commande==0)
{
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Tu dois choisir une ligne d'apres le tableau"), QMessageBox::Cancel);
    return;
}

if(!co.idExists(id_commande))
{
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("Le id n'existe pas !"), QMessageBox::Cancel);
}
int id_client=c.chercherIdClientByFullName( Client_FullName);
int id_livreur=c.chercherIdLivreurByFullName( Livreur_FullName);

commandes co( id_commande,id_client, id_livreur, QDate::currentDate(), "En attente",nom_produit,type_produit,prix);
bool test=co.modifier();

if(test)
{
    QMessageBox::information(nullptr, QObject::tr(""),
                          QObject::tr("Modification avec succées"), QMessageBox::Cancel);
    ui->tableView_commande->setModel(co.afficher());

    ui->nom_commande_mod->clear();
    ui->type_commande_mod->clear();
    ui->prix_commande_mod->clear();
    ui->statut_commande_mod->setCurrentIndex(0);

    stat_commande();

    //calendrier

     QCalendarWidget* calendarWidget = ui->calendarWidget;

     // Clear existing date text formats
     calendarWidget->setDateTextFormat(QDate(), QTextCharFormat());

     QList<QDate> datesList = co.getDatesFromDatabase();

     for (const QDate& targetDate : datesList)
     {
         QTextCharFormat format = calendarWidget->dateTextFormat(targetDate);
         format.setForeground(QColor(144, 238, 144));
         calendarWidget->setDateTextFormat(targetDate, format);
     }
}
else
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                          QObject::tr("Modification échoué"), QMessageBox::Cancel);
}
}

void MainWindow::on_bt_supprimer_commande_clicked()
{



    int id_commande=ui->id_commande->text().toInt();
    if(!co.idExists(id_commande) && id_commande==0)
    {
        QMessageBox::critical(nullptr, QObject::tr(""),
                              QObject::tr("Le id n'existe pas !"), QMessageBox::Cancel);
        return;

    }
    else
    {
        bool test =co.supprimer(id_commande);
        if(test)
        {
            QMessageBox::information(nullptr, QObject::tr(""),
                                  QObject::tr("Suppression avec succées"), QMessageBox::Cancel);
            ui->tableView_commande->setModel(co.afficher());

            ui->nom_commande_mod->clear();
            ui->type_commande_mod->clear();
            ui->prix_commande_mod->clear();
            ui->statut_commande_mod->setCurrentIndex(0);
            ui->id_commande->clear();

            stat_commande();

            //calendrier

             QCalendarWidget* calendarWidget = ui->calendarWidget;

             // Clear existing date text formats
             calendarWidget->setDateTextFormat(QDate(), QTextCharFormat());

             QList<QDate> datesList = co.getDatesFromDatabase();

             for (const QDate& targetDate : datesList)
             {
                 QTextCharFormat format = calendarWidget->dateTextFormat(targetDate);
                 format.setForeground(QColor(144, 238, 144));
                 calendarWidget->setDateTextFormat(targetDate, format);
             }
        }
        else
        {
            QMessageBox::warning(nullptr, QObject::tr(""),
                                  QObject::tr("Suppression échoué!"), QMessageBox::Cancel);
        }
    }
}

void MainWindow::on_tableView_commande_clicked(const QModelIndex &index)
{
    //etape1: numero du ligne ! clicked !
    QAbstractItemModel* model = ui->tableView_commande->model();

        int row = index.row();
    //etape2:  table du format matrice , recuperation du donne
        QString id_commande = model->data(model->index(row, 0)).toString();
        int id_client = model->data(model->index(row, 1)).toInt();
        int id_livreur = model->data(model->index(row, 2)).toInt();
        QString statut = model->data(model->index(row, 4)).toString();
        QString  nom= model->data(model->index(row, 5)).toString();
        QString type = model->data(model->index(row, 6)).toString();
        QString prix = model->data(model->index(row, 7)).toString();


        //etape3: insertion dans ui  ( lineEdit , comboBox)

        ui->nom_commande_mod->setText(nom);
        ui->statut_commande_mod->setCurrentText(statut);
        ui->nom_commande_mod->setText(nom);
        ui->prix_commande_mod->setText(prix);
        ui->id_commande->setText(id_commande);
        ui->type_commande_mod->setText(type);


        QString Client_fullName=c.ChercherFullNameClientById( id_client);
        QString Livreur_fullName=c.ChercherFullNameLivreurById( id_livreur);

        ui->client_commande_mod->setCurrentText(Client_fullName);
        ui->livreur_commande_mod->setCurrentText(Livreur_fullName);
}

void MainWindow::stat_commande()
{
  //refesh , supprimer les donnés qui sont dans le label
    QList<QWidget*> childWidgets = ui->label_stat_commande->findChildren<QWidget*>();
        for (QWidget* childWidget : childWidgets) {
            childWidget->deleteLater();

        }
        //the clear didnt work, but my goal is when i second click this button it deleted old chart and renders a new one
        ui->label_stat_commande->clear();
        ui->label_stat_commande->hide();


    QMap<QString, int> stats = co.statistiquesParLivreur();

    QPieSeries *series = new QPieSeries();

    //QPieSlice
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        series->append(it.key(), it.value());
    }

    // Define a list of green-related colors
    QList<QColor> colors;
    colors.append(QColor(130, 190, 149)); // Your main green color
    colors.append(QColor(144, 238, 144)); // Light Green
    colors.append(QColor(60, 179, 113));  // Medium Sea Green
    colors.append(QColor(0, 128, 0));      // Green
    colors.append(QColor(34, 139, 34));    // Forest Green
    colors.append(QColor(0, 255, 127));    // Spring Green
    colors.append(QColor(50, 205, 50));     // Lime Green
    colors.append(QColor(152, 251, 152));  // Pale Green
    colors.append(QColor(0, 100, 0));      // Dark Green
    colors.append(QColor(127, 255, 0));    // Chartreuse

    // Assign colors to slices
    int index = 0;
    for (auto slice : series->slices()) {
        if (index < colors.size()) {
            slice->setBrush(colors[index]);
            index++;
        }
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Statistiques des Commandes par livreur");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    chartView->setFixedSize(ui->label_stat_commande->size());
    chartView->setParent(ui->label_stat_commande);
    ui->label_stat_commande->setStyleSheet("background:transparent; color:black;");

    ui->label_stat_commande->show();
}


void MainWindow::stat_client()
{
  //refesh , supprimer les donnés qui sont dans le label
    QList<QWidget*> childWidgets = ui->label_stat_client->findChildren<QWidget*>();
        for (QWidget* childWidget : childWidgets) {
            childWidget->deleteLater();

        }
        //the clear didnt work, but my goal is when i second click this button it deleted old chart and renders a new one
        ui->label_stat_client->clear();
        ui->label_stat_client->hide();


    QMap<QString, int> stats = c.statistiquesParSexe();

    QPieSeries *series = new QPieSeries();

    //QPieSlice
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        series->append(it.key(), it.value());
    }

    // Define a list of green-related colors
    QList<QColor> colors;
    colors.append(QColor(130, 190, 149)); // Your main green color
    colors.append(QColor(144, 238, 144)); // Light Green
    colors.append(QColor(60, 179, 113));  // Medium Sea Green
    colors.append(QColor(0, 128, 0));      // Green
    colors.append(QColor(34, 139, 34));    // Forest Green
    colors.append(QColor(0, 255, 127));    // Spring Green
    colors.append(QColor(50, 205, 50));     // Lime Green
    colors.append(QColor(152, 251, 152));  // Pale Green
    colors.append(QColor(0, 100, 0));      // Dark Green
    colors.append(QColor(127, 255, 0));    // Chartreuse

    // Assign colors to slices
    int index = 0;
    for (auto slice : series->slices()) {
        if (index < colors.size()) {
            slice->setBrush(colors[index]);
            index++;
        }
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Statistiques des Commandes par livreur");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    chartView->setFixedSize(ui->label_stat_client->size());
    chartView->setParent(ui->label_stat_client);
    ui->label_stat_client->setStyleSheet("background:transparent; color:black;");

    ui->label_stat_client->show();
}

void MainWindow::on_bt_pdf_client_clicked()
{
    QString strStream;
    QTextStream out(&strStream);

    const int rowCount = ui->tableView_client->model()->rowCount()-1;
    const int columnCount = ui->tableView_client->model()->columnCount()-1;

    out << "<html>\n"
           "<head>\n"
           "<meta Content=\"Text/html; charset=Windows-1251\">\n"
           "<title>%1</title>\n"
           "<style>\n"
           "table {\n"
           "    width: 100%;\n"
           "    border-collapse: collapse;\n"
           "}\n"
           "th, td {\n"
           "    padding: 8px;\n"
           "    text-align: left;\n"
           "    border-bottom: 1px solid #ddd;\n"
           "}\n"
           "tr:nth-child(even) {\n"
           "    background-color: #f2f2f2;\n"
           "}\n"
           "</style>\n"
           "</head>\n"
           "<body bgcolor=#ffffff link=#5000A0>\n"
           "<center> <H1>Liste des Clients</H1></center><br/><br/>\n"
           "<img src=\"path/to/your/image.jpg\" alt=\"Description of image\" style=\"max-width: 100%; height: auto;\">\n"
           "<table>\n";

    // headers
    out << "<thead><tr bgcolor=#f0f0f0> <th>Numero</th>";
    for (int column = 0; column < columnCount; column++)
    {
        if (!ui->tableView_client->isColumnHidden(column))
        {
            out << QString("<th>%1</th>").arg(ui->tableView_client->model()->headerData(column, Qt::Horizontal).toString());
        }
    }
    out << "</tr></thead>\n";

    // data table
    for (int row = 0; row < rowCount; row++)
    {
        out << "<tr> <td>" << row + 1 << "</td>";
        for (int column = 0; column < columnCount; column++)
        {
            if (!ui->tableView_client->isColumnHidden(column))
            {
                QString data = ui->tableView_client->model()->data(ui->tableView_client->model()->index(row, column)).toString().simplified();
                out << QString("<td>%1</td>").arg((!data.isEmpty()) ? data : QString("&nbsp;"));
            }
        }
        out << "</tr>\n";
    }



    QString fileName = QFileDialog::getSaveFileName((QWidget *)0, "Sauvegarder en PDF", QString(), "*.pdf");
    if (QFileInfo(fileName).suffix().isEmpty())
    {
        fileName.append(".pdf");
    }

    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPageSize(QPrinter::A4);
    printer.setOutputFileName(fileName);

    QTextDocument doc;
    doc.setHtml(strStream);//variable out appliquer sur document
    doc.print(&printer);

}

void MainWindow::on_bt_pdf_commande_clicked()
{
    QString strStream;
    QTextStream out(&strStream);

    const int rowCount = ui->tableView_commande->model()->rowCount();
    const int columnCount = ui->tableView_commande->model()->columnCount();

    out << "<html>\n"
           "<head>\n"
           "<meta Content=\"Text/html; charset=Windows-1251\">\n"
           "<title>%1</title>\n"
           "<style>\n"
           "table {\n"
           "    width: 100%;\n"
           "    border-collapse: collapse;\n"
           "}\n"
           "th, td {\n"
           "    padding: 8px;\n"
           "    text-align: left;\n"
           "    border-bottom: 1px solid #ddd;\n"
           "}\n"
           "tr:nth-child(even) {\n"
           "    background-color: #f2f2f2;\n"
           "}\n"
           "</style>\n"
           "</head>\n"
           "<body bgcolor=#ffffff link=#5000A0>\n"
           "<center> <H1>Liste des Commandes</H1></center><br/><br/>\n"
           "<img src=\"path/to/your/image.jpg\" alt=\"Description of image\" style=\"max-width: 100%; height: auto;\">\n"
           "<table>\n";

    // headers
    out << "<thead><tr bgcolor=#f0f0f0> <th>Numero</th>";
    for (int column = 0; column < columnCount; column++)
    {
        if (!ui->tableView_commande->isColumnHidden(column))
        {
            out << QString("<th>%1</th>").arg(ui->tableView_commande->model()->headerData(column, Qt::Horizontal).toString());
        }
    }
    out << "</tr></thead>\n";

    // data table
    for (int row = 0; row < rowCount-1; row++)
    {
        out << "<tr> <td>" << row + 1 << "</td>";
        for (int column = 0; column < columnCount; column++)
        {
            if (!ui->tableView_commande->isColumnHidden(column))
            {
                QString data = ui->tableView_commande->model()->data(ui->tableView_commande->model()->index(row, column)).toString().simplified();
                out << QString("<td>%1</td>").arg((!data.isEmpty()) ? data : QString("&nbsp;"));
            }
        }
        out << "</tr>\n";
    }



    QString fileName = QFileDialog::getSaveFileName((QWidget *)0, "Sauvegarder en PDF", QString(), "*.pdf");
    if (QFileInfo(fileName).suffix().isEmpty())
    {
        fileName.append(".pdf");
    }

    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPageSize(QPrinter::A4);
    printer.setOutputFileName(fileName);

    QTextDocument doc;
    doc.setHtml(strStream);
    doc.print(&printer);

}


void MainWindow::on_bt_retour_calendrier_to_commande_clicked()
{
    ui->login->hide();
    ui->gestion_commande_calendrier->hide();
    ui->gestion_client->hide();
    ui->gestion_commande->show();
}

void MainWindow::on_logout_calendrier_clicked()
{
    ui->login->show();
    ui->gestion_commande_calendrier->hide();
    ui->gestion_client->hide();
    ui->gestion_commande->hide();
}

void MainWindow::on_bt_calendrier_go_to_commande_clicked()
{
    ui->login->hide();
    ui->gestion_commande_calendrier->hide();
    ui->gestion_client->hide();
    ui->gestion_commande->show();
}

void MainWindow::on_bt_calendrier_go_to_client_clicked()
{
    ui->login->hide();
    ui->gestion_commande_calendrier->hide();
    ui->gestion_client->show();
    ui->gestion_commande->hide();
}

void MainWindow::on_bt_commande_go_to_calendrier_clicked()
{
    ui->login->hide();
    ui->gestion_commande_calendrier->show();
    ui->gestion_client->hide();
    ui->gestion_commande->hide();
}

void MainWindow::on_bt_stat_commande_clicked()
{
    stat_commande();
}

void MainWindow::on_bt_stat_client_clicked()
{
    stat_client();
}

void MainWindow::on_calendarWidget_clicked(const QDate &date)
{
    ui->tableView_calendrier->setModel(co.afficherByDate(date));
}

void MainWindow::on_bt_go_to_mdpOublier_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);

}

void MainWindow::on_annuler_mdpOublier_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_bt_envoyer_mdpOublier_code_clicked()
{

        QString telephone=ui->telephone_mdpOublier->text();
bool test =c.TelephoneExists(telephone);
if(test)
{

        QString code_generer = generateRandomCode(6); // Generate a 6-character code
        QString message = "Your verification code is: " + code_generer;
        code=code_generer;

        TwilioManager sms;
        sms.sendSMS(message);

        QMessageBox::information(nullptr, QObject::tr(""),
                              QObject::tr("Un code de sécurité a été envoyer à votre numero!"), QMessageBox::Cancel);
}
else
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                          QObject::tr("Le numero de telephone n'a pas relié à aucune compte !"), QMessageBox::Cancel);
}


}

void MainWindow::on_confirmer_mdpOublier_clicked()
{
    QString email=ui->login_email->text();
QString code_user=ui->code_mdpOublier->text();
if(code_user==code)
{
   QString message=c.GetMdpClientByTelephone(ui->telephone_mdpOublier->text());
   QMessageBox::information(nullptr, QObject::tr("Mot de passe"), message, QMessageBox::Cancel);
   ui->stackedWidget->setCurrentIndex(1);
}
}

QString MainWindow::generateRandomCode(int length) {
    const QString characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    QString randomCode;

    for (int i = 0; i < length; ++i) {
        int index = rand() % characters.length();
        randomCode.append(characters[index]);
    }

    return randomCode;
}


