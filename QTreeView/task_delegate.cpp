#include "task_delegate.h"
#include <QDebug>
Task_Delegate::Task_Delegate(QObject *parent) : QStyledItemDelegate(parent)
{

}

void Task_Delegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    //用siblingAtColumn强制获取当前行第0列的子节点，只使用index可能会传入第一列的数据，例如应该传入0，0却成了0，1
    if(index.column() == 1 && index.model()->hasChildren(index.siblingAtColumn(0)))
    {
        int progress = index.data(Qt::UserRole).toInt();

        QStyleOptionProgressBar progressBar;
        progressBar.rect = option.rect.adjusted(2,2,-2,-2);
        progressBar.minimum = 0;
        progressBar.maximum = 100;
        progressBar.progress = progress;
        progressBar.text = QString::number(progress) + "%";
        progressBar.textVisible = true;
        progressBar.state = QStyle::State_Enabled;

        QApplication::style()->drawControl(QStyle::CE_ProgressBar, &progressBar, painter);

    }
    else
        QStyledItemDelegate::paint(painter, option, index);
}
