#ifndef TACHE_H
#define TACHE_H

#include <QString>
#include <QDate>

class Tache {
public:
    Tache(const QString& id, const QString& nom, const QString& description,
          int priorite, const QDate& dateEcheance, bool terminee = false);

    // Getters
    QString getId() const { return id; }
    QString getNom() const { return nom; }
    QString getDescription() const { return description; }
    int getPriorite() const { return priorite; }
    QDate getDateEcheance() const { return dateEcheance; }
    bool estTerminee() const { return terminee; }

    // Setters
    void setTerminee(bool terminee) { this->terminee = terminee; }

    // Méthode pour obtenir un texte formaté
    QString getTexteFormate() const;

private:
    QString id;
    QString nom;
    QString description;
    int priorite;
    QDate dateEcheance;
    bool terminee;
};

#endif // TACHE_H