#ifndef U_PIC_H
#define U_PIC_H

#include <QWidget>
#include <QLabel>
#include <QPixmap>
#include "user_picture_save.h"
class U_Pic : public QLabel
{
    Q_OBJECT
public:
    explicit U_Pic(QWidget *parent = nullptr);
    void setAvatar(const QPixmap &pixmap);
    void setAvatarFile(const QString &file);
protected:
    void paintEvent(QPaintEvent *e);

private:
    void updatePix();
    QPixmap old_Map;
    QPixmap new_Map;
private slots:
    void receivedPath(QString &path);
signals:

};

#endif // U_PIC_H
