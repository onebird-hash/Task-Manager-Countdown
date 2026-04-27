#include "user_color.h"
#include "user_massage.h"

User_Color::User_Color(QWidget *parent) : QWidget(parent)
{
    u_color = User_Massage::instance().getUserColor();
    connect(&User_Massage::instance(), &User_Massage::sendColor, this, &User_Color::receiveColor);
}

void User_Color::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    // 圆角半径（可根据需要调整，也可以从样式表动态获取）
    int radius = 12;
    QPainterPath path;
    path.addRoundedRect(rect(), radius, radius);
    QLinearGradient gradient(0, 0, 0, height());
    QBrush brush;

    if(u_color == "red")
    {
        gradient.setColorAt(0.0, QColor(255,69,0));
        gradient.setColorAt(0.5, QColor(255,140,0));
        gradient.setColorAt(1, QColor(255,165,0));
        brush = gradient;
    }
    else if(u_color == "green")
    {
        gradient.setColorAt(0.0, QColor(124,252,0));
        gradient.setColorAt(1, QColor(152,251,152));
        brush = gradient;
    }
    else if(u_color == "blue")
    {
        gradient.setColorAt(0.0, QColor(30,144,255));
        gradient.setColorAt(0.5, QColor(0,191,255));
        gradient.setColorAt(1, QColor(0,255,255));
        brush = gradient;
    }
    else if(u_color == "grey")
    {
        gradient.setColorAt(0.0, QColor(211,211,211));
        gradient.setColorAt(1, QColor(230,230,250));
        brush = gradient;
    }
    else if(u_color == "white")
    {
        brush = QColor(255,255,255);
    }
     painter.fillPath(path, brush);
}

void User_Color::receiveColor(QString &color)
{
    u_color = color;
    update();
}
