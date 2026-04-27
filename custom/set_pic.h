#ifndef SET_PIC_H
#define SET_PIC_H

#include <QWidget>
#include <QLabel>
#include <QPixmap>
#include <QPaintEvent>
#include <QPainter>
#include <QMouseEvent>
#include "user_picture_save.h"

class set_Pic : public QLabel
{
    Q_OBJECT
public:
    explicit set_Pic(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent* e) override;
    void mousePressEvent(QMouseEvent *ev) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void setAvatar(const QPixmap &pixmap);
    void setAvatarFile(const QString &file);
private:
    QPixmap old_map;
    QPixmap new_map;
    QPixmap camera;
    bool hovered;

    bool isPointInCircle(const QPoint &pos) const;
    void updatePix();
signals:
    void sendPath(QString path);
};

#endif // SET_PIC_H
