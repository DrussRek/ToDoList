#ifndef TACHEWIDGET_H
#define TACHEWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include "../models/Tache.h"  // Chemin relatif corrigé

class TacheWidget : public QWidget {
    Q_OBJECT

public:
    explicit TacheWidget(const Tache& tache, QWidget *parent = nullptr);

    QString getTacheId() const { return tacheId; }
    void setTerminee(bool terminee);
    QSize sizeHint() const override;

signals:
    void supprimerDemande(const QString& id);
    void terminerDemande(const QString& id);

private:
    QString tacheId;
    QLabel* label;
    QPushButton* boutonSupprimer;
    QPushButton* boutonTerminer;

    void setupUi();
};

#endif // TACHEWIDGET_H