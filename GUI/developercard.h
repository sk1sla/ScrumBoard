#ifndef DEVELOPERCARD_H
#define DEVELOPERCARD_H

#include <QFrame>
class DeveloperCard : public QFrame
{
    Q_OBJECT

public:

    explicit DeveloperCard(int id, const QString &name, QWidget *parent = nullptr);
    int getDeveloperId() const;

signals:

    void deleteRequested(DeveloperCard *card);

private:

    int developerId;
    QString developerName;

};

#endif // DEVELOPERCARD_H
