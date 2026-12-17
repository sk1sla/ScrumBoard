#include <QTextEdit>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QString>
#include <QLabel>
#include <QPushButton>
#include <QInputDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QList>
#include <QFileDialog>
#include <QMessageBox>
#include "developercard.h"
#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("ScrumBoard");
    resize(1400, 750);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *rootLayout = new QVBoxLayout(central);

    rootLayout->setSpacing(12);
    rootLayout->setContentsMargins(15, 15, 15, 15);

    QHBoxLayout *toolbar = new QHBoxLayout();

    QPushButton *saveButton = new QPushButton("Сохранить");
    QPushButton *loadButton = new QPushButton("Загрузить");

    toolbar->addWidget(saveButton);
    toolbar->addWidget(loadButton);
    toolbar->addStretch();

    rootLayout->addLayout(toolbar);

    QHBoxLayout *mainLayout = new QHBoxLayout();

    mainLayout->setSpacing(12);

    rootLayout->addLayout(mainLayout);

    QString names[5] = {"Devs", "Tasks", "In Progress", "Blocked", "Done"};

    for (int i = 0; i < 5; i++) {
        create_column(i, names[i], i < 2);

        mainLayout->addWidget(columns[i], 1);
    }

    connect(saveButton, &QPushButton::clicked, this, &MainWindow::saveBoard);

    connect(loadButton, &QPushButton::clicked, this, &MainWindow::loadBoard);
}

MainWindow::~MainWindow() = default;

void MainWindow::create_column(int index, const QString &name, bool canAdd) {
    columns[index] = new QWidget;

    columnLayouts[index] = new QVBoxLayout(columns[index]);

    QHBoxLayout *header = new QHBoxLayout;

    QLabel *title = new QLabel(name);

    QPushButton *addButton = new QPushButton("+");

    addButtons[index] = addButton;

    addButton->setVisible(canAdd);

    if (index == 0) {
        connect(addButton, &QPushButton::clicked, this, &MainWindow::addDeveloper);
    }
    if (index == 1) {
        connect(addButton, &QPushButton::clicked, this, &MainWindow::addTask);
    }

    addButton->setVisible(canAdd);

    header->addWidget(title);
    header->addStretch();
    header->addWidget(addButton);

    columnLayouts[index]->addLayout(header);
    columnLayouts[index]->addStretch();

    columns[index]->setObjectName("ScrumColumn");
}

void MainWindow::addDeveloper()
{
    bool ok;

    QString name = QInputDialog::getText(this, "New Developer", "Enter developer name:", QLineEdit::Normal, "", &ok);

    if (ok && !name.trimmed().isEmpty()) {

        name = name.trimmed();

        int developerId = board.add_developer(name.toStdString());

        createDeveloper(developerId, name);
    }
}

void MainWindow::createDeveloper(int id, const QString &name)
{
    DeveloperCard *card = new DeveloperCard(id, name);

    columnLayouts[0]->insertWidget(columnLayouts[0]->count() - 1, card);

    connect(card, &DeveloperCard::deleteRequested, this, &MainWindow::deleteDeveloper);

    for (int i = 1; i < 5; i++) {
        QList<TaskCard*> cards = columns[i]->findChildren<TaskCard*>();

        for (TaskCard *taskCard : cards) {
            taskCard->addDeveloperOption(id, name);
        }
    }
}

void MainWindow::deleteDeveloper(DeveloperCard *card)
{
    int developerId = card->getDeveloperId();

    bool removed = board.remove_developer(developerId);

    if (!removed) {
        return;
    }

    for (int i = 1; i < 5; i++) {

        QList<TaskCard*> cards = columns[i]->findChildren<TaskCard*>();

        for (TaskCard *taskCard : cards) {

            taskCard->removeDeveloperOption(developerId);

            if (taskCard->getDeveloperId() == -1) {

                int oldColumn = taskCard->getColumnIndex();

                if (oldColumn != 1) {

                    columnLayouts[oldColumn]->removeWidget(taskCard);

                    taskCard->setParent(columns[1]);
                    taskCard->setColumnIndex(1);

                    columnLayouts[1]->insertWidget(columnLayouts[1]->count() - 1, taskCard);

                    taskCard->show();
                }
            }
        }
    }

    columnLayouts[0]->removeWidget(card);

    card->deleteLater();
}


void MainWindow::addTask()
{
    QDialog dialog(this);
    dialog.setWindowTitle("New Task");
    dialog.resize(350, 250);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);

    QLineEdit *titleInput = new QLineEdit;
    titleInput->setPlaceholderText("Task title");

    QTextEdit *descriptionInput = new QTextEdit;
    descriptionInput->setPlaceholderText("Task description");

    layout->addWidget(new QLabel("Title:"));
    layout->addWidget(titleInput);

    layout->addWidget(new QLabel("Description:"));
    layout->addWidget(descriptionInput);

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);

    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {

        QString title = titleInput->text().trimmed();
        QString description = descriptionInput->toPlainText().trimmed();

        if (!title.isEmpty()) {
            createTask(title, description);
        }
    }
}



void MainWindow::createTask(const QString &title, const QString &description
    )
{
    int taskId = board.add_task(
        title.toStdString(),
        description.toStdString()
        );

    TaskCard *card = new TaskCard(taskId, title, description);

    for (const Developer &developer : board.get_developers()) {
        card->addDeveloperOption(developer.id, QString::fromStdString(developer.name));
    }

    columnLayouts[1]->insertWidget(columnLayouts[1]->count() - 1, card);

    connect(card, &TaskCard::deleteRequested, this, &MainWindow::deleteTask);

    connect(card, &TaskCard::moveRequested, this, &MainWindow::moveTask);

    connect(card, &TaskCard::developerChanged, this, &MainWindow::changeTaskDeveloper);
}


void MainWindow::deleteTask(TaskCard *card)
{
    int taskId = card->getTaskId();

    bool removed = board.remove_task(taskId);

    if (!removed) {
        return;
    }

    int currentColumn = card->getColumnIndex();

    columnLayouts[currentColumn]->removeWidget(card);

    card->deleteLater();
}



void MainWindow::moveTask(TaskCard *card, int targetColumn)
{
    int oldColumn = card->getColumnIndex();

    if (oldColumn == targetColumn) {
        return;
    }

    if (targetColumn < 1 || targetColumn > 4) {
        return;
    }

    int taskId = card->getTaskId();

    const Task* currentTask = nullptr;

    for (const Task &task : board.get_tasks()) {
        if (task.id == taskId) {
            currentTask = &task;
            break;
        }
    }

    if (currentTask == nullptr) {
        return;
    }

    TaskStatus newStatus;

    switch (targetColumn) {
        case 1:
            if (currentTask->devId == -1) {
                newStatus = TaskStatus::Backlog;
            }
            else {
                newStatus = TaskStatus::Assigned;
            }
            break;

        case 2:
            newStatus = TaskStatus::InProgress;
            break;

        case 3:
            newStatus = TaskStatus::Blocked;
            break;

        case 4:
            newStatus = TaskStatus::Done;
            break;

        default:
            return;
        }

    if (!board.change_status(taskId, newStatus)) {
        return;
    }

    columnLayouts[oldColumn]->removeWidget(card);

    card->setParent(columns[targetColumn]);
    card->setColumnIndex(targetColumn);

    columnLayouts[targetColumn]->insertWidget(columnLayouts[targetColumn]->count() - 1, card);

    card->show();
}



void MainWindow::changeTaskDeveloper(TaskCard *card, int developerId)
{
    int taskId = card->getTaskId();

    bool success = board.assign_task(taskId, developerId);

    if (!success) {
        return;
    }

    if (developerId == -1) {

        int oldColumn = card->getColumnIndex();

        if (oldColumn != 1) {

            columnLayouts[oldColumn]->removeWidget(card);

            card->setParent(columns[1]);
            card->setColumnIndex(1);

            columnLayouts[1]->insertWidget(columnLayouts[1]->count() - 1, card);

            card->show();
        }
    }
}


void MainWindow::saveBoard()
{
    QString filename = QFileDialog::getSaveFileName(this, "Сохранить доску", "", "JSON Files (*.json)");

    if (filename.isEmpty()) {
        return;
    }

    if (!filename.endsWith(".json", Qt::CaseInsensitive)) {
        filename += ".json";
    }

    bool success = board.save_to_file(filename.toStdString());

    if (success) {
        QMessageBox::information(this, "Сохранение", "Доска успешно сохранена!");
    }
    else {
        QMessageBox::warning(this, "Ошибка", "Не удалось сохранить доску.");
    }
}


void MainWindow::loadBoard()
{
    QString filename = QFileDialog::getOpenFileName(this, "Загрузить доску", "", "JSON Files (*.json)");

    if (filename.isEmpty()) {
        return;
    }

    QMessageBox::StandardButton answer = QMessageBox::question(this, "Загрузка", "Текущая доска будет заменена. Продолжить?", QMessageBox::Yes | QMessageBox::No);

    if (answer != QMessageBox::Yes) {
        return;
    }

    bool success = board.load_from_file(filename.toStdString());

    if (!success) {
        QMessageBox::warning(this, "Ошибка", "Не удалось загрузить доску.");

        return;
    }

    rebuildBoardUI();

    QMessageBox::information(this, "Загрузка", "Доска успешно загружена!");
}


void MainWindow::rebuildBoardUI()
{
    QList<DeveloperCard*> developers = columns[0]->findChildren<DeveloperCard*>();

    for (DeveloperCard *card : developers) {
        columnLayouts[0]->removeWidget(card);
        delete card;
    }

    for (int i = 1; i < 5; i++) {

        QList<TaskCard*> tasks = columns[i]->findChildren<TaskCard*>();

        for (TaskCard *card : tasks) {
            columnLayouts[i]->removeWidget(card);
            delete card;
        }
    }

    for (const Developer &developer : board.get_developers()) {

        createDeveloper(
            developer.id,
            QString::fromStdString(developer.name)
            );
    }

    for (const Task &task : board.get_tasks()) {

        TaskCard *card = new TaskCard(task.id, QString::fromStdString(task.title), QString::fromStdString(task.description));

        for (const Developer &developer : board.get_developers()) {

            card->addDeveloperOption(developer.id, QString::fromStdString(developer.name));
        }

        card->setDeveloperId(task.devId);

        int columnIndex = 1;

        switch (task.status) {
            case TaskStatus::Backlog:
            case TaskStatus::Assigned:
                columnIndex = 1;
                break;

            case TaskStatus::InProgress:
                columnIndex = 2;
                break;

            case TaskStatus::Blocked:
                columnIndex = 3;
                break;

            case TaskStatus::Done:
                columnIndex = 4;
                break;
            }

        card->setColumnIndex(columnIndex);

        columnLayouts[columnIndex]->insertWidget(columnLayouts[columnIndex]->count() - 1, card);

        connect(card, &TaskCard::deleteRequested, this, &MainWindow::deleteTask);

        connect(card, &TaskCard::moveRequested, this, &MainWindow::moveTask);

        connect(card, &TaskCard::developerChanged, this, &MainWindow::changeTaskDeveloper);
    }
}
