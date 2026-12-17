#include "taskcard.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMenu>
#include <QAction>
#include <QSignalBlocker>


TaskCard::TaskCard(int id, const QString &title, const QString &description, QWidget *parent)
    : QFrame(parent),
    taskId(id),
    taskTitle(title),
    taskDescription(description)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Maximum);

    QLabel *titleLabel = new QLabel(taskTitle);
    QLabel *descrLabel = new QLabel(taskDescription);

    developerBox = new QComboBox;
    developerBox->addItem("Не назначен", -1);

    QPushButton *deleteButton = new QPushButton("-");

    descrLabel->setWordWrap(true);

    deleteButton->setFixedSize(25, 25);

    QVBoxLayout *textLayout = new QVBoxLayout();

    textLayout->addWidget(titleLabel);
    textLayout->addWidget(descrLabel);

    QHBoxLayout *developerLayout = new QHBoxLayout();

    developerLayout->addWidget(new QLabel("Разработчик:"));
    developerLayout->addWidget(developerBox);

    textLayout->addLayout(developerLayout);

    textLayout->setSpacing(5);

    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->addLayout(textLayout);
    mainLayout->addStretch();
    mainLayout->addWidget(deleteButton, 0, Qt::AlignTop);

    connect(deleteButton, &QPushButton::clicked, this, [this]() {
        emit deleteRequested(this);
    });
    connect(developerBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int index) {

                int id = developerBox->itemData(index).toInt();

                developerId = id;

                emit developerChanged(this, id);
            });
}

int TaskCard::getColumnIndex() const
{
    return columnIndex;
}

void TaskCard::setColumnIndex(int index)
{
    columnIndex = index;
}

int TaskCard::getTaskId() const
{
    return taskId;
}

void TaskCard::contextMenuEvent(QContextMenuEvent *event)
{
    QMenu menu(this);

    QString columnNames[] = {"Tasks", "In Progress", "Blocked", "Done"};

    for (int i = 0; i < 4; i++) {

        int targetColumn = i + 1;

        if (targetColumn == columnIndex) {
            continue;
        }

        QAction *action = menu.addAction(columnNames[i]);
        action->setData(targetColumn);
    }

    QAction *selectedAction = menu.exec(event->globalPos());

    if (selectedAction) {

        int targetColumn = selectedAction->data().toInt();

        emit moveRequested(this, targetColumn);
    }
}

void TaskCard::addDeveloperOption(int id, const QString &name)
{
    if (developerBox->findData(id) != -1) {
        return;
    }

    developerBox->addItem(name, id);
}

void TaskCard::setDeveloperId(int id)
{
    int index = developerBox->findData(id);

    if (index == -1) {
        return;
    }

    developerId = id;

    QSignalBlocker blocker(developerBox);
    developerBox->setCurrentIndex(index);
}

void TaskCard::removeDeveloperOption(int id)
{
    int index = developerBox->findData(id);

    if (index == -1) {
        return;
    }

    QSignalBlocker blocker(developerBox);

    developerBox->removeItem(index);

    if (developerId == id) {
        developerId = -1;

        int unassignedIndex = developerBox->findData(-1);

        if (unassignedIndex != -1) {
            developerBox->setCurrentIndex(unassignedIndex);
        }
    }
}

int TaskCard::getDeveloperId() const
{
    return developerId;
}
