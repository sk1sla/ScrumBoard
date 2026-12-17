#include "developercard.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

DeveloperCard::DeveloperCard(int id, const QString &name, QWidget *parent)
    : QFrame(parent),
    developerId(id),
    developerName(name)
{
    QLabel *nameLabel = new QLabel(developerName);

    QPushButton *deleteButton = new QPushButton("-");

    deleteButton->setFixedSize(25, 25);

    QHBoxLayout *layout = new QHBoxLayout(this);

    layout->addWidget(nameLabel);
    layout->addStretch();
    layout->addWidget(deleteButton);

    connect(deleteButton, &QPushButton::clicked, this, [this]() {
        emit deleteRequested(this);
    });
}

int DeveloperCard::getDeveloperId() const
{
    return developerId;
}