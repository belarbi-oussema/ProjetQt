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
    ui->login->show();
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
                  ui->gestion_commande->show();

                  role=c.GetMdpByEmail(email,password);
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
    ui->gestion_client->show();

}

void MainWindow::on_bt_client_go_to_commande_clicked()
{
    ui->login->hide();
    ui->gestion_client->hide();
    ui->gestion_commande->show();
}

void MainWindow::on_logout_client_clicked()
{
    ui->gestion_client->hide();
    ui->gestion_commande->hide();
    ui->login->show();

}

void MainWindow::on_logout_commande_clicked()
{
    ui->gestion_client->hide();
    ui->gestion_commande->hide();
    ui->login->show();
}

void MainWindow::stat_commande()
{
    QList<QWidget*> childWidgets = ui->label_stat_commande->findChildren<QWidget*>();
        for (QWidget* childWidget : childWidgets) {
            childWidget->deleteLater();

        }
        //the clear didnt work, but my goal is when i second click this button it deleted old chart and renders a new one
        ui->label_stat_commande->clear();
        ui->label_stat_commande->hide();

    int s0, s1;

    s0 = co.countStatut("Actif");
    s1 = co.countStatut("Inactif");





    int total = s0 + s1   ;
    // Calculate percentages
        float x = (total != 0) ? (s0 * 100.0f) / total : 0.0f;
        float x1 = (total != 0) ? (s1 * 100.0f) / total : 0.0f;


        // Adjust the percentages to ensure they sum up to 100%
        float totalPercentage = x + x1  ;
        if (totalPercentage != 100.0f && total != 0) {
            float correction = 100.0f - totalPercentage;
            x += correction;  // Apply correction to one of the slices (usually the largest one)
        }



//qDebug() <<  x <<endl;
// 3 jour  33.00 %
    QString ch1 = QString("Actif %1%").arg(QString::number(x, 'f', 2));
    QString ch2 = QString("Inactif %2%").arg(QString::number(x1, 'f', 2));






    QPieSeries *series=new QPieSeries();
    series->setHoleSize(0.35);

    QPieSlice *slice= series->append(ch1,x);
    slice->setLabelVisible();
    slice->setLabelColor(QColor(Qt::white));
        slice->setBrush(QColor(Qt::white));

    QPieSlice *slice1= series->append(ch2,x1);
    slice1->setLabelVisible();
    slice1->setLabelColor(QColor(Qt::white));
    slice1->setBrush(QColor(Qt::black));


    QChart *chart=new QChart();
    chart->addSeries(series);
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QBrush backgroundBrush(QColor(187,93,87,0));
    chart->setBackgroundBrush(backgroundBrush);
    QChartView *chartview=new QChartView(chart);
    chartview->setRenderHint(QPainter::Antialiasing);
    chartview->setFixedSize(ui->label_stat_commande->size());
    chartview->setParent(ui->label_stat_commande);
    ui->label_stat_commande->setStyleSheet("background:transparent; color:black; ");
    ui->label_stat_commande->show();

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
