#ifndef TASK_VIEW_H
#define TASK_VIEW_H

#include <QWidget>
#include <QTreeView>
#include <QMenu>
#include <QStandardPaths>
#include <QDir>
#include <QSortFilterProxyModel>
#include <QEvent>
#include <QKeyEvent>
#include "task_delegate.h"
#include "task_model.h"

class Task_View : public QTreeView
{
    Q_OBJECT
public:
    explicit Task_View(QWidget *parent = nullptr);
    ~Task_View();

private:
    Task_Model *m_model;
    QString m_savePath;
    void createNewRow(QStandardItem *parentItem, int row = -1);
    void initSavePath();
    QSortFilterProxyModel *proxyModel = nullptr;
protected:
    void keyPressEvent(QKeyEvent *event) override;
signals:

public slots:
    void receivedNewFile();
    void receivedTimeSort();
private slots:
    void onCustomContextMenu(const QPoint &pos);
    void actionAddChild();
    void actionInsertSibling();
    void actionRename();
    void actionSetTime();
    void actionDelete();

};

#endif // TASK_VIEW_H
