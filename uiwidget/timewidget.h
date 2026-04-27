#ifndef TIMEWIDGET_H
#define TIMEWIDGET_H

#include <QWidget>

namespace Ui {
class timeWidget;
}

class timeWidget : public QWidget
{
    Q_OBJECT
    //向 Qt 的元对象系统注册一个名为 opacity 的属性。
    //double：属性的类型。
    //READ opacity：指定一个读函数（必须 const，返回属性值）。
    //WRITE setOpacity：指定一个写函数（返回 void，接受一个 double 参数）。
    //Q_PROPERTY 宏会生成一些内部代码，使得 QPropertyAnimation 可以通过名称（字符串 "opacity"）来动态调用 setOpacity() 函数。
    Q_PROPERTY(double opacity READ opacity WRITE setOpacity)
public:
    explicit timeWidget(QWidget *parent = nullptr);
    ~timeWidget();
    void showMessage(const QString &text, QWidget *parent);
    void SetText(const QString &text);
    void start();
    //实现 WRITE 函数，更新内部存储并真正改变窗口的透明度。
    void setOpacity(double opacity);
    //实现 READ 函数，返回当前存储的透明度值。
    double opacity() const { return m_opacity; }
private:
    Ui::timeWidget *ui;
    double m_opacity;
    QTimer *timer;
};

#endif // TIMEWIDGET_H
