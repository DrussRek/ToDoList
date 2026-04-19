#include "ListeTaches.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

ListeTaches::ListeTaches(QObject *parent) : QObject(parent) {}

void ListeTaches::ajouterTache(const Tache& tache) {
    taches.append(tache);
    emit tacheAjoutee(tache);
    emit listeModifiee();
}

void ListeTaches::supprimerTache(const QString& id) {
    for (auto it = taches.begin(); it != taches.end(); ++it) {
        if (it->getId() == id) {
            taches.erase(it);
            emit tacheSupprimee(id);
            emit listeModifiee();
            return;
        }
    }
}

void ListeTaches::marquerCommeTerminee(const QString& id) {
    for (auto& tache : taches) {
        if (tache.getId() == id) {
            tache.setTerminee(true);
            emit tacheModifiee(id);
            emit listeModifiee();
            return;
        }
    }
}

Tache ListeTaches::getTache(const QString& id) const {
    for (const auto& tache : taches) {
        if (tache.getId() == id) {
            return tache;
        }
    }
    return Tache("", "", "", 0, QDate());
}

QList<Tache> ListeTaches::getTaches() const {
    return taches;
}

QList<Tache> ListeTaches::getTachesTriees(int critereTri) const {
    QList<Tache> sorted = taches;

    switch (critereTri) {
        case 0: // Par priorité
            std::sort(sorted.begin(), sorted.end(), [](const Tache& a, const Tache& b) {
                return a.getPriorite() > b.getPriorite();
            });
            break;
        case 1: // Par date
            std::sort(sorted.begin(), sorted.end(), [](const Tache& a, const Tache& b) {
                return a.getDateEcheance() < b.getDateEcheance();
            });
            break;
        case 2: // Par statut
            std::sort(sorted.begin(), sorted.end(), [](const Tache& a, const Tache& b) {
                if (a.estTerminee() != b.estTerminee()) {
                    return !a.estTerminee(); // Non terminées en premier
                }
                return a.getPriorite() > b.getPriorite();
            });
            break;
    }

    return sorted;
}

bool ListeTaches::sauvegarder(const QString& fichier) const {
    QFile file(fichier);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Impossible d'ouvrir le fichier pour écriture:" << fichier;
        return false;
    }

    QTextStream out(&file);
    for (const auto& tache : taches) {
        out << tache.getNom() << ";" << tache.getDescription() << ";"
            << tache.getPriorite() << ";" << tache.getDateEcheance().toString("dd/MM/yyyy")
            << ";" << tache.estTerminee() << "\n";
    }

    file.close();
    return true;
}

bool ListeTaches::charger(const QString& fichier) {
    QFile file(fichier);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Impossible d'ouvrir le fichier pour lecture:" << fichier;
        return false;
    }

    taches.clear();

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split(';');
        if (parts.size() == 5) {
            QString nom = parts[0];
            QString description = parts[1];
            int priorite = parts[2].toInt();
            QDate dateEcheance = QDate::fromString(parts[3], "dd/MM/yyyy");
            bool terminee = parts[4].toInt();

            if (!dateEcheance.isValid()) {
                dateEcheance = QDate::currentDate();
            }

            taches.append(Tache("", nom, description, priorite, dateEcheance, terminee));
        }
    }

    file.close();
    emit listeModifiee();
    return true;
}