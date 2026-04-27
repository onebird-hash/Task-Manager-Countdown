#include "u_pic.h"
#include <QPainter>
#include <QDebug>
#include <QBitmap>

U_Pic::U_Pic(QWidget *parent) : QLabel(parent)
{
    setFixedSize(90,90);
    setScaledContents(false);
    connect(&User_Picture_Save::instance(), &User_Picture_Save::sendChanged, this, &U_Pic::receivedPath);
}
//把Label设置成圆形，有一个默认图片，可以通过设置改变图片
void U_Pic::setAvatarFile(const QString &file)
{
    old_Map.load(file);
    updatePix();
    update();
}

void U_Pic::setAvatar(const QPixmap &pixmap)
{
    old_Map = pixmap;
    updatePix();
    update();
}
void U_Pic::updatePix()
{
    //判断原始图片是否为空
    if(old_Map.isNull())return;
    //获取显示图片的控件大小
    QSize pic_size = size();
    //对图片进行缩放处理，使其大小尽可能贴合控件大小
    //Qt::KeepAspectRatioByExpanding对图片进行比例缩放，直到图片能占满设定区域
    QPixmap cut = old_Map.scaled(pic_size, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    //对缩放后的图片长宽和设定区域长宽进行比较，并从中心裁剪多余部分
    if(cut.width() > pic_size.width() || cut.height() > pic_size.height())
    {
        int x = cut.width() - pic_size.width();
        int y = cut.height() - pic_size.height();
        cut = cut.copy(x, y, pic_size.width(), pic_size.height());
    }
    //不要在一个 QPixmap 被 QPainter 锁定时调用任何修改其内容的函数（fill()、load()、convertFromImage() 等）。
    //确保 QPainter 对象已经完全销毁后再操作该 QPixmap。
    //设定圆形遮罩部分
    QPixmap rounded(pic_size);
    //设定圆形遮罩部分全部为透明，否则会出现圆形区域外呈现黑色或者白色
    rounded.fill(Qt::transparent);//先执行
    //设置画笔在给定区域绘图
    QPainter painter(&rounded);//后执行
    //设定抗锯齿效果
    painter.setRenderHint(QPainter::Antialiasing);
    //创建一个椭圆容器
    QPainterPath path;
    //以缩放后的图片长宽作为椭圆的长宽，也就是绘制裁剪区域大小
    path.addEllipse(0, 0, cut.width(), cut.height());
    //设置裁切区域，设置后，图片只显示设定的裁切区域内容
    painter.setClipPath(path);
    //在设定区域内画出图片
    painter.drawPixmap(0, 0, cut);
    //将结果赋值给存储图片的变量
    new_Map = rounded;
}

void U_Pic::paintEvent(QPaintEvent *e)
{
    QPainter painter(this);
    if(new_Map.isNull())
    {
        old_Map.load(User_Picture_Save::instance().currentPath());
        updatePix();
        painter.drawPixmap(rect(),new_Map);
    }
    else
        painter.drawPixmap(rect(),new_Map);
}

void U_Pic::receivedPath(QString &path)
{
    setAvatarFile(path);
}
