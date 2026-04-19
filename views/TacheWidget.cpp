#include "TacheWidget.h"
#include <QFontMetrics>

TacheWidget::TacheWidget(const Tache& tache, QWidget *parent)
    : QWidget(parent), tacheId(tache.getId()) {
    setupUi();

    // Configurer le label avec les données de la tâche
    label->setText(tache.getTexteFormate());
    label->setProperty("priorite", tache.getPriorite());
    label->setProperty("terminee", tache.estTerminee());

    // Désactiver le bouton Terminer si la tâche est déjà terminée
    boutonTerminer->setEnabled(!tache.estTerminee());
}

void TacheWidget::setupUi() {
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(5, 5, 5, 5);
    layout->setSpacing(10);

    // Label pour afficher les informations de la tâche
    label = new QLabel(this);
    label->setObjectName("tacheLabel");
    label->setWordWrap(true);
    label->setTextFormat(Qt::RichText);
    label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::MinimumExpanding);
    label->setMinimumHeight(40);
    layout->addWidget(label, 1);

    // Bouton Supprimer
    boutonSupprimer = new QPushButton("×", this);
    boutonSupprimer->setObjectName("boutonSupprimer");
    boutonSupprimer->setFixedSize(24, 24);
    boutonSupprimer->setToolTip("Supprimer la tâche");
    boutonSupprimer->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    layout->addWidget(boutonSupprimer);

    // Bouton Terminer
    boutonTerminer = new QPushButton("✓", this);
    boutonTerminer->setObjectName("boutonTerminer");
    boutonTerminer->setFixedSize(24, 24);
    boutonTerminer->setToolTip("Marquer comme terminée");
    boutonTerminer->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    layout->addWidget(boutonTerminer);

    // Connexions
    connect(boutonSupprimer, &QPushButton::clicked, [this]() {
        emit supprimerDemande(tacheId);
    });

    connect(boutonTerminer, &QPushButton::clicked, [this]() {
        emit terminerDemande(tacheId);
    });
}

void TacheWidget::setTerminee(bool terminee) {
    QString text = label->text();
    if (!terminee && text.contains("(Terminée)")) {
        text = text.replace(" (Terminée)", "");
    } else if (terminee && !text.contains("(Terminée)")) {
        text += " (Terminée)";
    }
    label->setText(text);
    label->setProperty("terminee", terminee);
    boutonTerminer->setEnabled(!terminee);
}

QSize TacheWidget::sizeHint() const {
    QSize baseSize = QWidget::sizeHint();
    if (label) {
        QFontMetrics fm(label->font());
        int textWidth = width() - 100;  // Largeur disponible
        if (textWidth <= 0) textWidth = 300;

        QRect textRect = fm.boundingRect(0, 0, textWidth, INT_MAX, Qt::TextWordWrap, label->text());
        int textHeight = textRect.height();

        return QSize(baseSize.width(), qMax(baseSize.height(), textHeight + 30));
    }
    return baseSize;
}

