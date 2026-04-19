#ifndef LISTETACHES_H
#define LISTETACHES_H

#include <QObject>
#include <QList>
#include <QDate>
#include "Tache.h"

class ListeTaches : public QObject {
    Q_OBJECT

public:
    explicit ListeTaches(QObject *parent = nullptr);

    // Gestion des tâches
    void ajouterTache(const Tache& tache);
    void supprimerTache(const QString& id);
    void marquerCommeTerminee(const QString& id);
    Tache getTache(const QString& id) const;
    QList<Tache> getTaches() const;
    QList<Tache> getTachesTriees(int critereTri) const;

    // Sauvegarde/Chargement
    bool sauvegarder(const QString& fichier) const;
    bool charger(const QString& fichier);

signals:
    void tacheAjoutee(const Tache& tache);
    void tacheSupprimee(const QString& id);
    void tacheModifiee(const QString& id);
    void listeModifiee();

private:
    QList<Tache> taches;
};

#endif // LISTETACHES_H