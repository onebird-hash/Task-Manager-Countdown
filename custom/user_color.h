#ifndef USER_COLOR_H
#define USER_COLOR_H

#include <QWidget>
#include <QPaintEvent>
#include <QColor>
#include <QPainter>
#include <QLinearGradient>


class User_Color : public QWidget
{
    Q_OBJECT
public:
    explicit User_Color(QWidget *parent = nullptr);
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    QColor u_color;
signals:

private slots:
    void receiveColor(QString &color);
};

#endif // USER_COLOR_H
