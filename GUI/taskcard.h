#ifndef TASKCARD_H
#define TASKCARD_H

#include <QContextMenuEvent>
#include <QFrame>
#include <QLabel>
#include <QComboBox>

class TaskCard : public QFrame
{
    Q_OBJECT

public:

    int getColumnIndex() const;
    void setColumnIndex(int index);
    int getTaskId() const;

    void setDeveloperId(int id);

    void addDeveloperOption(int id, const QString &name);
    void removeDeveloperOption(int id);

    int getDeveloperId() const;


    explicit TaskCard(int id, const QString &title, const QString &description, QWidget *parent = nullptr);

signals:

    void deleteRequested(TaskCard *card);
    void moveRequested(TaskCard *card, int targetColumn);
    void developerChanged(TaskCard *card, int developerId);

protected:

    void contextMenuEvent(QContextMenuEvent *event) override;

private:

    int taskId;
    QString taskTitle;
    QString taskDescription;

    int developerId = -1;

    QComboBox *developerBox;

    int columnIndex = 1;

};


#endif // TASKCARD_H
