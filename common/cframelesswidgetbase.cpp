#include "cframelesswidgetbase.h"
#include <qt_windows.h>
#include <windows.h>
#include <windowsx.h>
#include <QDebug>

CFrameLessWidgetBase::CFrameLessWidgetBase(QWidget *parent) : QWidget(parent)
{
    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowMinMaxButtonsHint);
    setAttribute(Qt::WA_Hover);
}

bool CFrameLessWidgetBase::nativeEvent(const QByteArray &eventType, void *message, long *result)
{
    //将message强制转换为MSG类型，以方便访问消息的具体类型
    MSG* param = static_cast<MSG*>(message);
    switch(param->message)
    {
    case WM_NCHITTEST:
    {
        *result = 0;
        //param->lParam 的低 16 位和高 16 位分别存储鼠标的屏幕坐标。
        //GET_X_LPARAM / GET_Y_LPARAM 宏提取出屏幕坐标。
        int nx = GET_X_LPARAM(param->lParam) - this->geometry().x();
        int ny = GET_Y_LPARAM(param->lParam) - this->geometry().y();
        //检测鼠标是否在窗口的边框内部区域，如果在内部区域
        if(nx > borderWidth && nx < this->width() - borderWidth &&
                ny > borderWidth && ny < this->height() - borderWidth)
        {
//            qDebug() << "in the title";
            if(childAt(nx,ny) != nullptr)
            return QWidget::nativeEvent(eventType, message, result);
        }
        if((nx>0) && (nx < borderWidth))
            *result = HTLEFT;
        if((nx > this->width() - borderWidth) && (nx < this->width()))
            *result = HTRIGHT;
        if ((ny > 0) && (ny < borderWidth))
            *result = HTTOP;
        if ((ny > this->height() - borderWidth) && (ny < this->height()))
            *result = HTBOTTOM;
        if((nx>0) && (nx < borderWidth + radius) && (ny > 0) && (ny < borderWidth + radius))
            *result = HTTOPLEFT;
        if ((nx > this->width() - borderWidth - radius) && (nx < this->width()) && (ny > 0) && (ny < borderWidth + radius))
            *result = HTTOPRIGHT;
        if ((nx > 0) && (nx < borderWidth + radius) && (ny > this->height() - borderWidth - radius) && (ny < this->height()))
            *result = HTBOTTOMLEFT;
        if ((nx > this->width() - borderWidth - radius) && (nx < this->width()) && (ny > this->height() - borderWidth - radius) && (ny < this->height()))
            *result = HTBOTTOMRIGHT;
        if(*result != 0)
            return true;
    }
    }
    return false;
}
