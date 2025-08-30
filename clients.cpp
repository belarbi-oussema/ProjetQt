#include "clients.h"
#include <QSqlQuery>
#include <QSqlQueryModel>
clients::clients()
{
    this->id_client=0;
    this->nom="";
    this->prenom="";
    this->email="";
    this->telephone="";
    this->adresse="";
    this->date_naissance=QDate::currentDate();
    this->gourvernorat="";
    this->delegation="";
    this->sexe="";
    this->role="";

}
clients::clients(int id_client, QString nom,QString prenom,QString email,QString telephone,QString adresse,QDate date_naissance,QString gouvernorat,QString delegation,QString role,QString sexe)
{
    this->id_client=id_client;
    this->nom=nom;
    this->prenom=prenom;
    this->email=email;
    this->telephone=telephone;
    this->adresse=adresse;
    this->date_naissance=date_naissance;
    this->gourvernorat=gouvernorat;
    this->delegation=delegation;
    this->sexe=sexe;
    this->role=role;

}
clients::clients(QString nom,QString prenom,QString email,QString telephone,QString adresse,QDate date_naissance,QString gouvernorat,QString delegation,QString role,QString sexe)
{
    this->nom=nom;
    this->prenom=prenom;
    this->email=email;
    this->telephone=telephone;
    this->adresse=adresse;
    this->date_naissance=date_naissance;
    this->gourvernorat=gouvernorat;
    this->delegation=delegation;
    this->sexe=sexe;
    this->role=role;

}


bool clients::ajouter()
{
QSqlQuery query;
query.prepare("INSERT INTO CLIENTS (nom,prenom,email,telephone,adresse,date_de_naissance,gouvernorat,delegation,role,sexe)"
              " VALUES (:nom,:prenom,:email,:telephone,:adresse,:date_naissance,:gouvernorat,:delegation,:role,:sexe)");

query.bindValue(":nom",nom);
query.bindValue(":prenom",prenom);
query.bindValue(":email",email);
query.bindValue(":telephone",telephone);
query.bindValue(":adresse",adresse);
query.bindValue(":date_naissance",date_naissance);
query.bindValue(":gouvernorat",gourvernorat);
query.bindValue(":delegation",delegation);
query.bindValue(":role",role);
query.bindValue(":sexe",sexe);


bool test=query.exec();
if(test)
    return true;
else
    return false;


}

bool clients::modifier()
{
QSqlQuery query;
query.prepare("UPDATE CLIENTS SET nom=:nom ,prenom=:prenom,email=:email,telephone=:telephone,adresse=:adresse,"
              "date_de_naissance=:date_naissance,gouvernorat=:gouvernorat,delegation=:delegation,role=:role,sexe=:sexe"
              "   WHERE ID_CLIENT=:id_client");

query.bindValue(":nom",nom);
query.bindValue(":prenom",prenom);
query.bindValue(":email",email);
query.bindValue(":telephone",telephone);
query.bindValue(":adresse",adresse);
query.bindValue(":date_naissance",date_naissance);
query.bindValue(":gouvernorat",gourvernorat);
query.bindValue(":delegation",delegation);
query.bindValue(":role",role);
query.bindValue(":sexe",sexe);
query.bindValue(":id_client",id_client);


bool test=query.exec();
if(test)
    return true;
else
    return false;
}

bool clients::supprimer(int id_client)
{
QSqlQuery query;
query.prepare("DELETE FROM CLIENTS WHERE ID_CLIENT=:id_client");
query.bindValue(":id_client",id_client);

bool test=query.exec();
if(test)
    return true;
else
    return false;
}

QSqlQueryModel* clients::afficher()
{
    //creation objet !!
QSqlQueryModel* model=new QSqlQueryModel();
 // appel du requet et inserer le resultat dans la nouvelle objet !!
model->setQuery("SELECT * FROM CLIENTS");

//retour du objet
return model;



}


QSqlQueryModel* clients::chercher(QString column,QString text)
{
QSqlQueryModel* model=new QSqlQueryModel();
model->setQuery("SELECT * FROM CLIENTS WHERE "+column+ " LIKE '%"+text+"%'");// WHERE NOM_PRODUIT LIKE '%PC%'
return model;
}

QSqlQueryModel* clients::tri(QString column,QString ordre)
{
QSqlQueryModel* model=new QSqlQueryModel();
model->setQuery("SELECT * FROM CLIENTS  ORDER BY "+column+" "+ordre);// ORDER BY column ASC
return model;
}

QMap<QString, int> clients::statistiquesParSexe() {
    QMap<QString, int> SexeStats;

    QSqlQuery query;
    query.prepare("SELECT Sexe, COUNT(*) as count FROM CLIENTS GROUP BY Sexe");
    if (query.exec()) {
        while (query.next()) {
            QString Sexe = query.value(0).toString();//Homme
            int count = query.value(1).toInt();//2
            SexeStats[Sexe] = count;
        }
    }

    return SexeStats;
}

bool clients::validateEmail(const QString &email)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM CLIENTS WHERE EMAIL = :email AND ROLE != 'CLIENT' ");
    query.bindValue(":email", email);

    return query.exec() && query.next();
}

bool clients::checkPassword(const QString &email, const QString &password)
{
    QSqlQuery query;
    query.prepare("SELECT MDP FROM CLIENTS WHERE EMAIL = :email");
    query.bindValue(":email", email);

    if (query.exec() && query.next()) {
        QString storedPassword = query.value("MDP").toString();
        return password == storedPassword;
    }
    return false;
}


QString clients::GetRoleByEmailAndMdp(const QString &email, const QString &password)
{
    QSqlQuery query;
    QString role="";

    query.prepare("SELECT ROLE FROM CLIENTS WHERE EMAIL = :email AND MDP=:MDP  ");
    query.bindValue(":email", email);
    query.bindValue(":MDP", password);

    if (query.exec() && query.next()) {
         role = query.value("ROLE").toString();
    }
    return role;
}


bool clients::idExists(int id)
{
QSqlQuery query;
int count=0;
query.prepare("SELECT COUNT(*) FROM CLIENTS WHERE ID_CLIENT = :id");
query.bindValue(":id", id);

if (query.exec() && query.next()) {
     count = query.value(0).toInt();
}
return count>0;//1>0 true // 0>0 false !
}

int clients::chercherIdClientByFullName(QString Client_FullName)
{
int id_client=0;
QSqlQuery query;
query.prepare("SELECT ID_CLIENT FROM CLIENTS WHERE prenom || ' ' || nom =:Client_FullName");
query.bindValue(":Client_FullName",Client_FullName);
if(query.exec() && query.next())
{

    id_client=query.value("ID_CLIENT").toInt();
}

return id_client;
}
int clients::chercherIdLivreurByFullName(QString Livreur_FullName)
{
int id_livreur=0;
QSqlQuery query;
query.prepare("SELECT ID_LIVREUR FROM LIVREURS WHERE prenom || ' ' || nom =:Livreur_FullName");
query.bindValue(":Livreur_FullName",Livreur_FullName);
if(query.exec() && query.next())
{

    id_livreur=query.value("ID_LIVREUR").toInt();
}

return id_livreur;
}


QString clients::ChercherFullNameLivreurById(int id_livreur)
{
QString FullName="";
QSqlQuery query;
query.prepare("SELECT prenom || ' ' || nom FROM LIVREURS WHERE ID_LIVREUR=:id");
query.bindValue(":id",id_livreur);
if(query.exec() && query.next())
{
    FullName=query.value(0).toString();

}
return FullName;
}
QString clients::ChercherFullNameClientById(int id_client)
{
    QString FullName="";
    QSqlQuery query;
    query.prepare("SELECT prenom || ' ' || nom FROM CLIENTS WHERE ID_CLIENT=:id");
    query.bindValue(":id",id_client);
    if(query.exec() && query.next())
    {
        FullName=query.value(0).toString();

    }
    return FullName;
}


bool clients::TelephoneExists(QString telephone)
{
QSqlQuery query;
int count=0;
query.prepare("SELECT COUNT(*) FROM CLIENTS WHERE TELEPHONE = :telephone");
query.bindValue(":telephone", telephone);

if (query.exec() && query.next()) {
     count = query.value(0).toInt();
}
return count>0;//1>0 true // 0>0 false !
}

QString clients::GetMdpClientByTelephone(QString telephone)
{
    QString message="";
    QSqlQuery query;
    query.prepare("SELECT MDP FROM CLIENTS WHERE TELEPHONE = :telephone");
    query.bindValue(":telephone", telephone);

    if (query.exec() && query.next()) {

        QString storedPassword = query.value("MDP").toString();
         message = QString("Votre mot de passe est : %1").arg(storedPassword);
    }

return message;
}
