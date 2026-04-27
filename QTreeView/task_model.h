#ifndef TASK_MODEL_H
#define TASK_MODEL_H

#include <QObject>
#include <QStandardItemModel>
#include <QVariant>
#include <QTimer>
#include <QTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>


class Task_Model : public QStandardItemModel
{
    Q_OBJECT
public:
    explicit Task_Model(QObject *parent = nullptr);
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QModelIndex addTask(const QModelIndex &parent = QModelIndex());

    QModelIndex insertTask(const QModelIndex &parent, int row, const QString &name = "新任务");
    void renameTask(const QModelIndex &index, const QString &newName);
    bool setTime(const QModelIndex &index, int totalMinutes);
    void removeTask(const QModelIndex &index);

    void saveToFile(const QString &fileName);
    void loadFromFile(const QString &fileName);

private:
    //递归保存
    QJsonArray saveRecursive(QStandardItem *parentItem);

    //递归读取
    void loadRecursive(QStandardItem *parentItem,const QJsonArray &childArray);

    void updateChildCheckState(QStandardItem *item, Qt::CheckState state);
    void updateParentStatus(QStandardItem *item);
    void updateCountdownRecursive(QStandardItem *item);
    //内部通用函数：创建一个包含三列的QList<QStandardItem*>
    QList<QStandardItem*> createRowData(const QString &name = "新任务");
    QTimer *m_minuteTimer;
signals:
    void taskTimeExpired(const QString &taskName);
private slots:
    void onMinuteTimerTimeout();//定时器槽函数
};

#endif // TASK_MODEL_H
