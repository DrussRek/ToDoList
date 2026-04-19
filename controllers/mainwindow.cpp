#include "mainwindow.h"
#include "../models/Tache.h"
#include "../models/ListeTaches.h"
#include "../views/TacheWidget.h"
#include <QApplication>
#include <QMessageBox>
#include <QDir>


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    // Initialiser le modèle
    modele = new ListeTaches(this);

    // Charger les styles
    loadStyles();

    // Configuration de l'interface
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Champs de saisie
    QHBoxLayout *inputLayout = new QHBoxLayout();
    nomEdit = new QLineEdit();
    nomEdit->setPlaceholderText("Nom de la tâche");
    nomEdit->setObjectName("champSaisie");

    descriptionEdit = new QLineEdit();
    descriptionEdit->setPlaceholderText("Description");
    descriptionEdit->setObjectName("champSaisie");

    prioriteSpinBox = new QSpinBox();
    prioriteSpinBox->setRange(1, 5);
    prioriteSpinBox->setObjectName("champSaisie");

    dateEcheanceEdit = new QDateEdit(QDate::currentDate());
    dateEcheanceEdit->setCalendarPopup(true);
    dateEcheanceEdit->setObjectName("champSaisie");

    inputLayout->addWidget(nomEdit);
    inputLayout->addWidget(descriptionEdit);
    inputLayout->addWidget(prioriteSpinBox);
    inputLayout->addWidget(dateEcheanceEdit);

    // Boutons
    ajouterButton = new QPushButton("Ajouter");
    ajouterButton->setObjectName("ajouterButton");

    sauvBouton = new QPushButton("Sauvegarder");
    sauvBouton->setObjectName("sauvBouton");

    inputLayout->addWidget(ajouterButton);
    inputLayout->addWidget(sauvBouton);

    // Boutons de tri
    QHBoxLayout *trierLayout = new QHBoxLayout();
    trierPrioriteButton = new QPushButton("Trier par priorité");
    trierPrioriteButton->setObjectName("boutonTri");

    trierDateButton = new QPushButton("Trier par date");
    trierDateButton->setObjectName("boutonTri");

    trierStatutButton = new QPushButton("Trier par statut");
    trierStatutButton->setObjectName("boutonTri");

    triLabel = new QLabel("Tri: Aucun");
    triLabel->setObjectName("triLabel");

    trierLayout->addWidget(trierPrioriteButton);
    trierLayout->addWidget(trierDateButton);
    trierLayout->addWidget(trierStatutButton);
    trierLayout->addWidget(triLabel);

    // Liste des tâches
    listeTaches = new QListWidget();
    listeTaches->setObjectName("listeTaches");
    listeTaches->setMinimumHeight(300);
    listeTaches->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    listeTaches->setUniformItemSizes(false);
    listeTaches->setWordWrap(true);
    listeTaches->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);

    // Ajout des layouts
    mainLayout->addLayout(trierLayout);
    mainLayout->addWidget(listeTaches);
    mainLayout->addLayout(inputLayout);

    // Connexions
    connect(ajouterButton, &QPushButton::clicked, this, &MainWindow::ajouterTache);
    connect(sauvBouton, &QPushButton::clicked, this, &MainWindow::sauvegarderTaches);

    connect(trierPrioriteButton, &QPushButton::clicked, this, &MainWindow::trierParPriorite);
    connect(trierDateButton, &QPushButton::clicked, this, &MainWindow::trierParDate);
    connect(trierStatutButton, &QPushButton::clicked, this, &MainWindow::trierParStatut);

    // Connexions avec le modèle
    connect(modele, &ListeTaches::tacheAjoutee, this, &MainWindow::afficherTaches);
    connect(modele, &ListeTaches::tacheSupprimee, this, &MainWindow::afficherTaches);
    connect(modele, &ListeTaches::tacheModifiee, this, &MainWindow::afficherTaches);
    connect(modele, &ListeTaches::listeModifiee, this, &MainWindow::afficherTaches);

    // Charger les tâches sauvegardées
    chargerTaches();
}

MainWindow::~MainWindow() {
    sauvegarderTaches();
}

void MainWindow::loadStyles() {
    QFile globalStyleFile(":/styles/global.qss");
    QFile buttonsStyleFile(":/styles/buttons.qss");
    QFile tasksStyleFile(":/styles/tasks.qss");
    QFile inputsStyleFile(":/styles/inputs.qss");

    if (globalStyleFile.open(QIODevice::ReadOnly)) {
        QString style = QLatin1String(globalStyleFile.readAll());
        qApp->setStyleSheet(style);
        globalStyleFile.close();
    }
    

    if (buttonsStyleFile.open(QIODevice::ReadOnly)) {
        QString style = QLatin1String(buttonsStyleFile.readAll());
        qApp->setStyleSheet(qApp->styleSheet() + style);
        buttonsStyleFile.close();
    }

    if (tasksStyleFile.open(QIODevice::ReadOnly)) {
        QString style = QLatin1String(tasksStyleFile.readAll());
        qApp->setStyleSheet(qApp->styleSheet() + style);
        tasksStyleFile.close();
    }

    if (inputsStyleFile.open(QIODevice::ReadOnly)) {
        QString style = QLatin1String(inputsStyleFile.readAll());
        qApp->setStyleSheet(qApp->styleSheet() + style);
        inputsStyleFile.close();
    }

}

void MainWindow::afficherTaches() {
    listeTaches->clear();

    for (const Tache& tache : modele->getTaches()) {
        TacheWidget* widget = new TacheWidget(tache, listeTaches);

        QListWidgetItem* item = new QListWidgetItem(listeTaches);
        item->setSizeHint(widget->sizeHint());
        listeTaches->addItem(item);
        listeTaches->setItemWidget(item, widget);

        // Connexions pour les actions sur les tâches
        connect(widget, &TacheWidget::supprimerDemande, this, &MainWindow::supprimerTache);
        connect(widget, &TacheWidget::terminerDemande, this, &MainWindow::marquerTacheTerminee);
    }
}

void MainWindow::ajouterTache() {
    QString nom = nomEdit->text().trimmed();
    QString description = descriptionEdit->text().trimmed();
    int priorite = prioriteSpinBox->value();
    QDate dateEcheance = dateEcheanceEdit->date();

    if (nom.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Le nom de la tâche doit être rempli.");
        return;
    }

    Tache nouvelleTache("", nom, description, priorite, dateEcheance);
    modele->ajouterTache(nouvelleTache);

    // Effacer les champs de saisie
    nomEdit->clear();
    descriptionEdit->clear();
    prioriteSpinBox->setValue(1);
    dateEcheanceEdit->setDate(QDate::currentDate());
}

void MainWindow::supprimerTache(const QString& id) {
    modele->supprimerTache(id);
}

void MainWindow::marquerTacheTerminee(const QString& id) {
    modele->marquerCommeTerminee(id);
}

void MainWindow::sauvegarderTaches() {
    QDir dir("../savedTasksFolder");
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    if (!modele->sauvegarder("../savedTasksFolder/savedTask.txt")) {
        QMessageBox::warning(this, "Erreur", "Impossible de sauvegarder les tâches.");
    }
}

void MainWindow::chargerTaches() {
    if (!modele->charger("../savedTasksFolder/savedTask.txt")) {
        QMessageBox::warning(this, "Erreur", "Impossible de charger les tâches.");
    }
}

void MainWindow::trierParPriorite() {
    triLabel->setText("Tri: Priorité");
    afficherTaches();  // Le modèle gère déjà le tri
}

void MainWindow::trierParDate() {
    triLabel->setText("Tri: Date");
    // Pour implémenter le tri par date, vous pourriez :
    // 1. Modifier getTaches() pour retourner les tâches triées
    // 2. Ou ajouter une méthode getTachesTrieesParDate()
    afficherTaches();
}

void MainWindow::trierParStatut() {
    triLabel->setText("Tri: Statut");
    // Même approche que pour le tri par date
    afficherTaches();
}