#include "task_model.h"
#include <QDebug>
#include <QFile>
Task_Model::Task_Model(QObject *parent) : QStandardItemModel(parent)
{
    // 设置列数（3列）
    setColumnCount(3);
    setHorizontalHeaderLabels({"任务名称","任务进度","任务剩余时间"});
    m_minuteTimer = new QTimer(this);
    connect(m_minuteTimer, &QTimer::timeout, this, &Task_Model::onMinuteTimerTimeout);
    m_minuteTimer->start(60000);
}

void Task_Model::saveToFile(const QString &fileName)
{
    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly)) return;

    QJsonArray rootArray = saveRecursive(invisibleRootItem());

    QJsonDocument doc(rootArray);
    file.write(doc.toJson());
    file.close();
}

QJsonArray Task_Model::saveRecursive(QStandardItem *parentItem)
{
    QJsonArray array;
    for(int i = 0; i < parentItem->rowCount(); i++)
    {
        QJsonObject obj;
        QStandardItem *nameItem = parentItem->child(i, 0);
        QStandardItem *progressItem = parentItem->child(i, 1);
        QStandardItem *timeItem = parentItem->child(i, 2);

        obj["name"] = nameItem->text();
        obj["checkState"] = (int)nameItem->checkState();
        obj["progress"] = progressItem->data(Qt::UserRole).toInt();
        obj["time"] = timeItem->data(Qt::UserRole + 1).toInt();

        //递归子节点
        if(nameItem->rowCount() > 0)
            obj["children"] = saveRecursive(nameItem);
        array.append(obj);
    }
    return array;
}

void Task_Model::loadFromFile(const QString &fileName)
{
    QFile file(fileName);
    if(!file.open(QIODevice::ReadOnly)) return;

    this->clear();//清空当前数据
    setHorizontalHeaderLabels({"任务名称","任务进度","任务剩余时间"});

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    loadRecursive(invisibleRootItem(), doc.array());
    file.close();
}

void Task_Model::loadRecursive(QStandardItem *parentItem, const QJsonArray &childArray)
{
    for(const QJsonValue &value : childArray)
    {
        QJsonObject obj = value.toObject();

        //使用之前写好的createRowData创建标准行
        QList<QStandardItem*> row = createRowData(obj["name"].toString());

        //恢复数据
        row[0]->setCheckState((Qt::CheckState)obj["checkState"].toInt());
        row[1]->setData(obj["progress"].toInt(), Qt::UserRole);
        row[2]->setData(obj["time"].toInt(), Qt::UserRole + 1);

        parentItem->appendRow(row);

        //如果有子节点，递归创建
        if(obj.contains("children"))
        {
            loadRecursive(row[0], obj["children"].toArray());
        }
    }
}

void Task_Model::onMinuteTimerTimeout()
{
    for(int i = 0; i < invisibleRootItem()->rowCount(); i++)
    {
        updateCountdownRecursive(invisibleRootItem()->child(i, 0));
    }
}

void Task_Model::updateCountdownRecursive(QStandardItem *item)
{
    if(!item) return;
    //获取当前行时间列
    QStandardItem *timeItme = nullptr;
    if(item->parent())
        timeItme = item->parent()->child(item->row(), 2);
    else
        timeItme = invisibleRootItem()->child(item->row(), 2);

    if(timeItme)
    {
        int currentMinutes = timeItme->data(Qt::UserRole + 1).toInt();
        if(currentMinutes > 0)
        {
            int nextMinutes = currentMinutes - 1;
            timeItme->setData(nextMinutes, Qt::UserRole + 1);

            //触发view更新显示
            QModelIndex idx = indexFromItem(timeItme);
            emit dataChanged(idx, idx, {Qt::DisplayRole});

            //检查是否刚刚结束
            if(nextMinutes == 0)
                emit taskTimeExpired(item->text());//发送任务名用于弹窗
        }
    }

    for(int i = 0; i < item->rowCount(); i++)
        updateCountdownRecursive(item->child(i, 0));

}


bool Task_Model::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if(role == Qt::CheckStateRole && index.column() == 0)
    {
        QStandardItem *item = itemFromIndex(index);
        Qt::CheckState newState = static_cast<Qt::CheckState>(value.toInt());
        //更新所有子节点
        updateChildCheckState(item, newState);

        bool result = QStandardItemModel::setData(index, value, role);
        //溯源更新所有父节点状态和进度
        updateParentStatus(item);
        return result;
    }
    return QStandardItemModel::setData(index,value,role);
}

QList<QStandardItem*> Task_Model::createRowData(const QString &name)
{
    QList<QStandardItem*> items;
    QStandardItem *nameItem = new QStandardItem(name);
    nameItem->setCheckable(true);//开启复选框

    QStandardItem *progressItem = new QStandardItem("");
    progressItem->setData(0, Qt::UserRole);

    QStandardItem *timeItem = new QStandardItem("0小时");
    timeItem->setData(0, Qt::UserRole + 1);

    items << nameItem << progressItem << timeItem;
    return items;
}


QModelIndex Task_Model::addTask(const QModelIndex &parent)
{
    QStandardItem *item = nullptr;
    if(!parent.isValid())
        item = invisibleRootItem();
    else
        item = itemFromIndex(parent);
    QList<QStandardItem*> newRow = createRowData();
    item->appendRow(newRow);
    //添加第一个子节点时刷新父节点的进度显示
    updateParentStatus(newRow.at(0));
    return indexFromItem(newRow.at(0));
}


QModelIndex Task_Model::insertTask(const QModelIndex &parent, int row, const QString &name)
{
    QStandardItem *item = nullptr;
    if(!parent.isValid())
        item = invisibleRootItem();
    else
        item = itemFromIndex(parent);
    QList<QStandardItem*> newRow = createRowData(name);
    item->insertRow(row, newRow);

    updateParentStatus(newRow.at(0));

    return indexFromItem(newRow.at(0));
}

void Task_Model::renameTask(const QModelIndex &index, const QString &newName)
{
    if(!index.isValid()) return;
    QModelIndex nameIndex = index.siblingAtColumn(0);
    setData(nameIndex, newName, Qt::EditRole);
}

void Task_Model::removeTask(const QModelIndex &index)
{
    if(!index.isValid()) return;
    //记录父节点
    QModelIndex parentIndex = index.parent();
    QStandardItem *parentItem = nullptr;
    if(parentIndex.isValid())
        parentItem = itemFromIndex(parentIndex);
    else
        parentItem = invisibleRootItem();
    //删除
    removeRow(index.row(), parentIndex);
    if(parentIndex.isValid())
        updateParentStatus(parentItem);
}

bool Task_Model::setTime(const QModelIndex &index, int totalMinutes)
{
    if(!index.isValid()) return false;
    QModelIndex timeIndex = index.siblingAtColumn(2);
    int finalMinutes = totalMinutes;
    // --- 约束 1：基础限制 0 - 72小时 ---
    finalMinutes = qBound(0, finalMinutes, 4320);

    // --- 约束 2：向上检查（子不能超过父） ---
    QModelIndex parentIdx = index.parent();
    if(parentIdx.isValid())
    {
        int parentTime = parentIdx.siblingAtColumn(2).data(Qt::UserRole + 1).toInt();
        if (finalMinutes > parentTime)
            finalMinutes = parentTime;
    }
    //约束3：向下检查（父任务不能低于子任务）
    QStandardItem *currentItem = itemFromIndex(index.siblingAtColumn(0));
    int maxChildTime = 0;
    for(int i = 0; i < currentItem->rowCount(); i++)
    {
        int childTime = currentItem->child(i, 2)->data(Qt::UserRole + 1).toInt();
        if(childTime > maxChildTime)
            maxChildTime = childTime;
    }
    if(finalMinutes < maxChildTime)
        finalMinutes = maxChildTime;
    setData(timeIndex, finalMinutes, Qt::UserRole + 1);

    return (finalMinutes == totalMinutes);
}

QVariant Task_Model::data(const QModelIndex &index, int role) const
{
    if(role == Qt::DisplayRole && index.column() == 2)
    {
        bool ok;
        int totalMinutes = index.data(Qt::UserRole + 1).toInt(&ok);
        if(!ok) return "0小时0分钟";

        if(totalMinutes == 0) return "0小时0分钟";

        int h = totalMinutes / 60;
        int m = totalMinutes % 60;

        if(h > 0) return QString("%1小时%2分钟").arg(h).arg(m);
        else return QString("%1分钟").arg(m);
    }
    if(index.column() == 0 && (role == Qt::CheckStateRole))
    {
        QStandardItem *item = itemFromIndex(index);
        //如果有子节点返回无效值
        if(item->rowCount() > 0)
        {
            return QVariant();
        }
    }

    return QStandardItemModel::data(index, role);
}

void Task_Model::updateChildCheckState(QStandardItem *item, Qt::CheckState state)
{
    for(int i = 0; i < item->rowCount(); i++)
    {
        QStandardItem *childItem = item->child(i, 0);
        childItem->setCheckState(state);
        updateChildCheckState(childItem, state);
    }
}

void Task_Model::updateParentStatus(QStandardItem *item)
{
    if(nullptr == item) return;
    if(item->rowCount() > 0)
    {
        int checkedCount = 0;
        int partialCount = 0;
        int total = item->rowCount();

        for(int i = 0; i < total; ++i)
        {
            Qt::CheckState state = item->child(i, 0)->checkState();
            if(Qt::Checked == state)    checkedCount++;
            else if(Qt::PartiallyChecked == state)  partialCount++;
        }

        if(checkedCount == total)
            item->setCheckState(Qt::Checked);
        else if(checkedCount == 0 && partialCount == 0)
            item->setCheckState(Qt::Unchecked);
        else
            item->setCheckState(Qt::PartiallyChecked);

        int progress = (total > 0) ? (checkedCount * 100 / total) : 0;


        QStandardItem *parentProgress = nullptr;

        if(item->parent())
        {
            parentProgress = item->parent()->child(item->row(), 1);
        }
        else
            parentProgress = this->item(item->row(), 1);

        if(parentProgress)
        {
            parentProgress->setData(progress, Qt::UserRole);
            QModelIndex pIndex = indexFromItem(parentProgress);
            if (pIndex.isValid()) {
                emit dataChanged(pIndex, pIndex); // 强制通知 Delegate 重新绘制 [cite: 36]
            }
        }
    }
    if(item->parent())
        updateParentStatus(item->parent());
}
