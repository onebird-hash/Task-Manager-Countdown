#include "task_view.h"
#include <QInputDialog>
#include <QTimeEdit>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QHeaderView>
#include <QDebug>
#include <QFormLayout>
#include <QSpinBox>
#include <QMessageBox>

Task_View::Task_View(QWidget *parent) : QTreeView(parent)
{
    m_model = new Task_Model(this);

    Task_Delegate *delegate = new Task_Delegate(this);
    setItemDelegateForColumn(1, delegate);
    setContextMenuPolicy(Qt::CustomContextMenu);
    //禁止所有默认的编辑触发方式
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setDragEnabled(true);                // 允许拖动
    setAcceptDrops(true);                // 允许放置
    setDropIndicatorShown(true);         // 显示放置指示器
    setDragDropMode(QAbstractItemView::InternalMove); // 仅允许内部移动

    proxyModel = new QSortFilterProxyModel(this);
    proxyModel->setDynamicSortFilter(false);
    proxyModel->setSortRole(Qt::UserRole + 1);
    proxyModel->setSourceModel(m_model);
    QTreeView::setModel(proxyModel);

    initSavePath();
    m_model->loadFromFile(m_savePath);
    connect(this, &Task_View::customContextMenuRequested, this, &Task_View::onCustomContextMenu);
    connect(m_model, &Task_Model::taskTimeExpired, this, [this](const QString &name)
    {
        QMessageBox::warning(this, "计时结束", QString("任务[%1]的时间已经耗尽").arg(name));
    });
}

Task_View::~Task_View() {
    // 控件销毁时（程序关闭时）自动保存
    if (m_model) {
        m_model->saveToFile(m_savePath);
    }
}



void Task_View::keyPressEvent(QKeyEvent *event)
{
    if(event->key() == Qt::Key_F2)
    {
        QModelIndex proxyIndex = currentIndex().siblingAtColumn(0);
        if(proxyIndex.isValid())
            edit(proxyIndex);
    }
    else
        QTreeView::keyPressEvent(event);
}

void Task_View::initSavePath()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

    //确保文件夹存在
    QDir dir(path);
    if(!dir.exists())
        dir.mkpath(".");

    m_savePath = path + "task_data.json";
}

void Task_View::onCustomContextMenu(const QPoint &pos)
{
    QModelIndex index = indexAt(pos);
    if(!index.isValid()) return;

    QMenu menu(this);
    QAction *newAct = menu.addAction("添加(N)", this, &Task_View::actionAddChild);
    newAct->setShortcut(Qt::Key_N);
    QAction *insertAct = menu.addAction("插入(I)", this, &Task_View::actionInsertSibling);
    insertAct->setShortcut(Qt::Key_I);
    QAction *renameAct = menu.addAction("重命名(M)", this, &Task_View::actionRename);
    renameAct->setShortcut(Qt::Key_M);
    QAction *timeAct = menu.addAction("设定时间(T)", this, &Task_View::actionSetTime);
    timeAct->setShortcut(Qt::Key_T);
    menu.addSeparator();
    QAction *deleteAct = menu.addAction("删除(D)", this, &Task_View::actionDelete);
    deleteAct->setShortcut(Qt::Key_D);


    menu.exec(viewport()->mapToGlobal(pos));
}

void Task_View::actionAddChild()
{
    // 1. 获取 View 当前选中的索引 (这是 Proxy Index)代理模型的索引
    QModelIndex proxyIdx = currentIndex();

    // 2. 转换成原始 Model 的索引 (Source Index)实际模型的索引
    QModelIndex sourceIdx = proxyModel->mapToSource(proxyIdx);

    // 3. 交给 Model 处理
    QModelIndex newSourceIdx = m_model->addTask(sourceIdx);

    // 4. 如果想在界面上滚动到新节点，需要再转回 Proxy Index
    QModelIndex newProxyIdx = proxyModel->mapFromSource(newSourceIdx);
    expand(proxyIdx);
    scrollTo(newProxyIdx);
//    QModelIndex index = currentIndex();
//    QModelIndex newIndex = m_model->addTask(index.siblingAtColumn(0));
//    expand(index);
//    scrollTo(newIndex);
}

void Task_View::actionInsertSibling()
{
    QModelIndex proxyIndex = currentIndex().siblingAtColumn(0);
    if (!proxyIndex.isValid()) return;

    QModelIndex index = proxyModel->mapToSource(proxyIndex);
    QModelIndex parentIndex = index.parent();

    int insertRow = index.row() + 1;
    QModelIndex newldx = m_model->insertTask(parentIndex, insertRow, "新同级任务");
    QModelIndex newProxyIdx = proxyModel->mapFromSource(newldx);
    scrollTo(newProxyIdx);
}

void Task_View::actionRename()
{
    QModelIndex proxyIndex = currentIndex().siblingAtColumn(0);
    if (!proxyIndex.isValid()) return;

    QModelIndex index = proxyModel->mapToSource(proxyIndex);
    QString oldName = index.data().toString();

    bool ok;
    QString newName = QInputDialog::getText(this, "重命名", "任务名称", QLineEdit::Normal, oldName, &ok);
    if(ok && !newName.isEmpty())
        m_model->renameTask(index, newName);
}

void Task_View::actionSetTime()
{
    QModelIndex proxyIndex = currentIndex();
    if (!proxyIndex.isValid()) return;
    QModelIndex index = proxyModel->mapToSource(proxyIndex);

    // 创建一个自定义对话框
    QDialog dlg(this);
    dlg.setWindowTitle("设定剩余时间 (最高72h)");
    QFormLayout *layout = new QFormLayout(&dlg);

    QSpinBox *hourSpin = new QSpinBox(&dlg);
    hourSpin->setRange(0, 72);
    hourSpin->setSuffix(" 小时");

    QSpinBox *minSpin = new QSpinBox(&dlg);
    minSpin->setRange(0, 59);
    minSpin->setSuffix(" 分钟");

    // 获取当前模型中的值并还原到输入框
    int currentTotal = index.siblingAtColumn(2).data(Qt::UserRole + 1).toInt();
    hourSpin->setValue(currentTotal / 60);
    minSpin->setValue(currentTotal % 60);

    layout->addRow("小时:", hourSpin);
    layout->addRow("分钟:", minSpin);

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() == QDialog::Accepted) {
       int total = (hourSpin->value() * 60) + minSpin->value();
       // 调用 Model 整合后的接口
       bool isok = m_model->setTime(index, total);
       if(!isok)
       {
           int actual = index.siblingAtColumn(2).data(Qt::UserRole + 1).toInt();
           QString actStr = QString("%1小时%2分钟").arg(actual/60).arg(actual%60);
           QMessageBox::information(this, "时间调整提示", QString("受到父任务或子任务时间限制，时间自动调整为：%1").arg(actStr));
       }
    }
}

void Task_View::actionDelete()
{
    QModelIndex proxyIdx = currentIndex();
    if(proxyIdx.isValid())
        m_model->removeTask(proxyModel->mapToSource(proxyIdx));
}


void Task_View::receivedNewFile()
{
    if (!m_model) return;
    // 传递无效索引 QModelIndex()，Model 内部会识别为 invisibleRootItem
    QModelIndex newIdx = m_model->addTask(QModelIndex());
    proxyModel->sort(proxyModel->sortColumn(), proxyModel->sortOrder());
    // 因为用了代理模型，需要把原始 Model 索引映射回 View 的索引才能选中或滚动
    QModelIndex proxyIdx = proxyModel->mapFromSource(newIdx);
    scrollTo(proxyIdx);
}

void Task_View::receivedTimeSort()
{
    static Qt::SortOrder order = Qt::AscendingOrder;
    proxyModel->sort(2, order);

    // 每次点击切换升序/降序
    order = (order == Qt::AscendingOrder) ? Qt::DescendingOrder : Qt::AscendingOrder;
}
