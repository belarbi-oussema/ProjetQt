#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "clients.h"
#include "commandes.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_login_2_clicked();
    void remplir_comboBox_client();
    void remplir_comboBox_livreur();

    void on_bt_commande_go_to_client_clicked();

    void on_bt_client_go_to_commande_clicked();

    void on_logout_client_clicked();

    void on_logout_commande_clicked();
    void stat_commande();

    void on_bt_ajouter_client_clicked();

    void on_bt_modifier_client_clicked();

    void on_bt_supprimer_client_clicked();

    void on_tableView_client_clicked(const QModelIndex &index);

    void on_bt_chercher_client_clicked();

    void on_bt_tri_client_clicked();

    void on_bt_chercher_commande_clicked();

    void on_bt_tri_commande_clicked();

    void on_bt_refresh_commande_clicked();

    void on_bt_refresh_client_clicked();

    void on_bt_ajouter_commande_clicked();

    void on_bt_modifier_commande_clicked();

    void on_bt_supprimer_commande_clicked();

    void on_tableView_commande_clicked(const QModelIndex &index);

    void stat_client();


    void on_bt_pdf_client_clicked();

    void on_bt_pdf_commande_clicked();

    void on_bt_retour_calendrier_to_commande_clicked();

    void on_logout_calendrier_clicked();

    void on_bt_calendrier_go_to_commande_clicked();

    void on_bt_calendrier_go_to_client_clicked();

    void on_bt_commande_go_to_calendrier_clicked();

    void on_bt_stat_commande_clicked();

    void on_bt_stat_client_clicked();

    void on_calendarWidget_clicked(const QDate &date);

    void on_bt_go_to_mdpOublier_clicked();

    void on_annuler_mdpOublier_clicked();

    void on_bt_envoyer_mdpOublier_code_clicked();

    void on_confirmer_mdpOublier_clicked();

    QString generateRandomCode(int length) ;

private:
    Ui::MainWindow *ui;
    clients c;
    commandes co;
    QString role;
    QString code;
};
#endif // MAINWINDOW_H
