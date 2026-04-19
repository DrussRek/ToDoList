#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDateEdit>
#include <QSpinBox>
#include <QLabel>
#include "../models/ListeTaches.h"
#include "../views/TacheWidget.h"


class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void ajouterTache();
    void supprimerTache(const QString& id);
    void marquerTacheTerminee(const QString& id);
    void sauvegarderTaches();
    void chargerTaches();
    void trierParPriorite();
    void trierParDate();
    void trierParStatut();

private:
    void loadStyles();
    void afficherTaches();

    ListeTaches* modele;
    QListWidget* listeTaches;
    QLineEdit* nomEdit;
    QLineEdit* descriptionEdit;
    QSpinBox* prioriteSpinBox;
    QDateEdit* dateEcheanceEdit;
    QPushButton* ajouterButton;
    QPushButton* sauvBouton;
    QPushButton* trierPrioriteButton;
    QPushButton* trierDateButton;
    QPushButton* trierStatutButton;
    QLabel* triLabel;
};

#endif // MAINWINDOW_H