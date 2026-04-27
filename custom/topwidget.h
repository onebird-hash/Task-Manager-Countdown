#ifndef TOPWIDGET_H
#define TOPWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <QPoint>
#include <QScreen>
#include <QGuiApplication>

class TopWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TopWidget(QWidget *parent = nullptr);
//    enum HideState { None, Left, Right, Top };
//    HideState m_hideState = None;
protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
private:
    QPoint newPoint;
    bool dragging = false;
signals:
    void windowMoving(const QPoint &newGlobalPos);
    void windowMoved();
};

#endif // TOPWIDGET_H
