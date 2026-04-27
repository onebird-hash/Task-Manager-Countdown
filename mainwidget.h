#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include <QEnterEvent>
#include "cframelesswidgetbase.h"

QT_BEGIN_NAMESPACE

namespace Ui { class MainWidget; }
enum DockEdge { None, Left, Right, Top, Bottom };

QT_END_NAMESPACE

class MainWidget : public CFrameLessWidgetBase
{
    Q_OBJECT
//    Q_PROPERTY(QPoint pos READ WRITE move);
public:
    MainWidget(QWidget *parent = nullptr);
    ~MainWidget();
    void checkEdgeStatus();
protected:
//    void paintEvent(QPaintEvent *event);
    void setUser();
    void setUI();
    void enterEvent(QEnterEvent *event);
    void leaveEvent(QEvent *event);
private:
    Ui::MainWidget *ui;
signals:

private slots:

    void receivedName(QString &name);
    void receivedSignature(QString &signature);

};
#endif // MAINWIDGET_H
