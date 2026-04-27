#include "topwidget.h"
#include <QAbstractAnimation>
#include <QPropertyAnimation>


TopWidget::TopWidget(QWidget *parent) : QWidget(parent)
{

}

void TopWidget::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        QWidget *topWindow = topLevelWidget();
        if (topWindow) {
        newPoint =  event->globalPos() - topWindow->frameGeometry().topLeft();
        dragging = true;
        event->accept();
        }
    }
    else {
            QWidget::mousePressEvent(event);
        }
}

void TopWidget::mouseMoveEvent(QMouseEvent *event)
{
    if(dragging && (event->buttons() & Qt::LeftButton))
    {
        QWidget *topWindow = topLevelWidget();
        if(topWindow)
        {
            QPoint newPos = event->globalPos() - newPoint;
            topWindow->move(newPos);
        }
        event->accept();
    }
    else {
        QWidget::mouseMoveEvent(event);
    }
}

void TopWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && dragging) {
        dragging = false;
        event->accept();

        QWidget *topWindow = this->window(); // 确保拿到的是 MainWidget [cite: 4]
        if (!topWindow) return;

        // 获取当前鼠标所在的屏幕区域 (多显示器兼容)
        QScreen *screen = QGuiApplication::screenAt(QCursor::pos());
        QRect screenRect = screen->availableGeometry();

        int shadowMargin = 6;  // 对应 MainWidget 布局的 Margin
        int threshold = 30;    // 靠近边缘多少像素触发吸附
        QPoint pos = topWindow->pos();
        bool needHide = false;
        QPoint targetPos = pos;

        // 逻辑判断：优先判断顶端吸附 (QQ 最常用)
        if (pos.y() + shadowMargin <= screenRect.top() + 5) { // 稍微碰触顶端
            // 向上隐藏：窗口高度全部移出，只留 2px
            targetPos.setY(screenRect.top() - topWindow->height() + 2);
            needHide = true;
        }
        else if (pos.x() + shadowMargin <= screenRect.left() + threshold) {
            // 向左隐藏
            targetPos.setX(screenRect.left() - topWindow->width() + 2);
            needHide = true;
        }
        else if (pos.x() + topWindow->width() - shadowMargin >= screenRect.right() - threshold) {
            // 向右隐藏
            targetPos.setX(screenRect.right() - 2);
            needHide = true;
        }

        if (needHide) {
            QPropertyAnimation *anim = new QPropertyAnimation(topWindow, "pos");
            anim->setDuration(250);
            anim->setEndValue(targetPos);
            anim->setEasingCurve(QEasingCurve::OutCubic);
            anim->start(QAbstractAnimation::DeleteWhenStopped);
        }
    } else {
        QWidget::mouseReleaseEvent(event);
    }
}
