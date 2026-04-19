#include <QString>
#include <QDate>
#include <QUuid>
#include "Tache.h"

Tache::Tache(const QString& id, const QString& nom, const QString& description,
             int priorite, const QDate& dateEcheance, bool terminee)
    : id(id.isEmpty() ? QUuid::createUuid().toString() : id),
      nom(nom),
      description(description),
      priorite(priorite),
      dateEcheance(dateEcheance),
      terminee(terminee)
{
}

QString Tache::getTexteFormate() const {
    QString prioriteStr;
    switch(priorite) {
        case 1: prioriteStr = "Faible"; break;
        case 2: prioriteStr = "Normale"; break;
        case 3: prioriteStr = "Moyenne"; break;
        case 4: prioriteStr = "Haute"; break;
        case 5: prioriteStr = "Urgent"; break;
        default: prioriteStr = "Inconnue";
    }

    return QString("<b>%1</b>: %2<br>Priorité: %3, Échéance: %4%5")
        .arg(nom)
        .arg(description)
        .arg(prioriteStr)
        .arg(dateEcheance.toString("dd/MM/yyyy"))
        .arg(terminee ? " (Terminée)" : "");
}