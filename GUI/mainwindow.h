#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "Board.h"
#include "taskcard.h"
#include "developercard.h"
#include <QMainWindow>
#include <QVBoxLayout>
#include <QString>
#include <QPushButton>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:

    void moveTask(TaskCard *card, int targetColumn);
    void changeTaskDeveloper(TaskCard *card, int developerId);
    void saveBoard();
    void loadBoard();

private:

    Board board;

    QWidget *columns[5];
    QPushButton *addButtons[5];
    QVBoxLayout *columnLayouts[5];

    void create_column(int index, const QString &name, bool canAdd);

    void addDeveloper();
    void createDeveloper(int id, const QString &name);
    void deleteDeveloper(DeveloperCard *card);

    void addTask();
    void createTask(const QString &title, const QString &description);
    void deleteTask(TaskCard *task);

    void rebuildBoardUI();
};
#endif // MAINWINDOW_H
