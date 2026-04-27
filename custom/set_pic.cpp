#include "set_pic.h"
#include <QFileDialog>
#include <QString>
#include <QDebug>
set_Pic::set_Pic(QWidget *parent) : QLabel(parent)
{
    setFixedSize(80,80);
    camera.load(":/icon/camera.png");
    setScaledContents(false);
    setCursor(Qt::PointingHandCursor);
    setMouseTracking(true);
}

void set_Pic::leaveEvent(QEvent *event)
{
    hovered = false;
    update();       // 恢复原样
    QLabel::leaveEvent(event);
}

void set_Pic::mouseMoveEvent(QMouseEvent *event)
{
    bool inside = isPointInCircle(event->pos());
    if (inside != hovered) {
        hovered = inside;
        update();
    }
    QLabel::mouseMoveEvent(event);
}
void set_Pic::mousePressEvent(QMouseEvent *ev)
{
    if(ev->button() == Qt::LeftButton)
    {
        QString filename = QFileDialog::getOpenFileName(this, tr("图片选择"),
                                     "/",
                                     tr("Images (*.png *.xpm *.jpg)"));
        if(filename.isEmpty()) {QLabel::mousePressEvent(ev);}
        else
        {
            setAvatarFile(filename);
            emit sendPath(filename);
        }
    }
    QLabel::mousePressEvent(ev);
}

void set_Pic::setAvatar(const QPixmap &pixmap)
{
    old_map = pixmap;
    updatePix();
    update();
}

void set_Pic::setAvatarFile(const QString &file)
{
    old_map.load(file);
    updatePix();
    update();
}

void set_Pic::paintEvent(QPaintEvent *)
{
    if(new_map.isNull())
    {
        old_map.load(User_Picture_Save::instance().currentPath());
        updatePix();
    }
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    painter.drawPixmap(rect(),new_map);

    if(hovered)
    {
        painter.save();
        //创建一个剪裁路径 clip，添加一个椭圆
        QPainterPath clip;
        //在两者之间选择较小的那个
        int meter = qMin(width(), height());
        clip.addEllipse(0, 0, meter, meter);
        painter.setClipPath(clip);
        //绘制半透明黑色遮罩，无边框。
        painter.setBrush(QColor(0,0,0,100));
        painter.setPen(Qt::NoPen);
        painter.drawRect(rect());

        if(!camera.isNull())
        {
            //大小取较小者的1/3
            int iconSize = qMin(width(),height()) / 3;
            //缩放相机图片到该大小，保持比例并平滑变化
            QPixmap Icon = camera.scaled(iconSize, iconSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            int x = (width() - Icon.width()) / 2;
            int y = (height() - Icon.height()) / 2;
            painter.drawPixmap(x,y,Icon);
        }
        //恢复之前保存的状态
        painter.restore();
    }
}

void set_Pic::updatePix()
{
    if(old_map.isNull()) return;
    //获取当前控件长宽
    QSize rectf = size();
    //比较图片大小和控件大小
    QPixmap map = old_map;
    map = map.scaled(rectf, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    if(map.width() > rectf.width() || map.height() > rectf.height())
    {
        int x = (rectf.width() - map.width()) / 2;
        int y = (rectf.height() - map.height()) / 2;
        map.copy(x, y, rectf.width(), rectf.height());
    }

    //创建圆形遮罩
    QPixmap cir(map);
    cir.fill(Qt::transparent);

    QPainter painter(&cir);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    QPainterPath path;
    path.addEllipse(0, 0, cir.width(), cir.height());
    painter.setClipPath(path);
    painter.drawPixmap(0, 0, map);
    new_map = cir;
}


bool set_Pic::isPointInCircle(const QPoint &pos) const
{
    //创建圆形遮罩并返回圆形区域
    QPainterPath circlePath;
    int meter = qMin(width(), height());
    circlePath.addEllipse(0, 0, meter, meter);
    //contains(pos) 判断点 pos 是否位于该路径所覆盖的区域内（包括边界），返回布尔值。
    return circlePath.contains(pos);
}
