#ifndef TASK_DELEGATE_H
#define TASK_DELEGATE_H

#include <QObject>
#include <QStyledItemDelegate>
#include <QApplication>
#include <QStyleOptionProgressBar>

class Task_Delegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit Task_Delegate(QObject *parent = nullptr);
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
signals:

};

#endif // TASK_DELEGATE_H
