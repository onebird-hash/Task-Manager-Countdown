#include "timewidget.h"
#include "ui_timewidget.h"
#include <QTime>
#include <QTimer>
#include <QColor>
#include <QPropertyAnimation>
#include <QScreen>

timeWidget::timeWidget(QWidget *parent) :
    QWidget(parent),
    timer(new QTimer(this)),
    ui(new Ui::timeWidget)
{

    ui->setupUi(this);
    // FramelessWindowHint：无边框窗口
    // Tool：作为工具窗口，不显示在任务栏
    // WindowStaysOnTopHint：窗口始终置顶
    this->setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowStaysOnTopHint);
    // 显示窗口时不获取焦点，避免干扰用户当前操作
    this->setAttribute(Qt::WA_ShowWithoutActivating);
    //表示该小部件应具有半透明背景，即小部件的任何非不透明区域将是半透明的，因为小部件将具有 alpha 通道。
    this->setAttribute(Qt::WA_TranslucentBackground);
    // 禁止鼠标事件
    this->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    ui->label->setStyleSheet("color:white;"
                             "font-family: 'Microsoft Yahei';"
                             "font-size: 16px;");
    m_opacity = 1.0;
    //创建一个动画对象，指定目标对象（this，即当前的 timeWidget 实例）和要动画的属性名（"opacity"）。
    QPropertyAnimation *m_animation = new QPropertyAnimation(this, "opacity");
    // 设置为单次触发，超时后自动停止，不再重复
    timer->setSingleShot(true);
    //当定时器超时后，启动动画。
    connect(timer, &QTimer::timeout, [=]()
    {
        m_animation->start();
    });
    //设置动画的持续时间（毫秒）。
    m_animation->setDuration(1000);
    //定义透明度从 1.0（完全不透明） 变化到 0.0（完全透明）。
    m_animation->setStartValue(1.0);
    m_animation->setEndValue(0.0);

    connect(m_animation, &QPropertyAnimation::finished, [=]()
    {
        this->close();
        deleteLater();
    });

}

void timeWidget::showMessage(const QString &text, QWidget *parent)
{
    //如果父对象为空则直接返回
    if(!parent) return;
    // 在堆上创建 timeWidget 对象，父窗口为 parent
    // 这样窗口关闭时会自动跟随父窗口，并且能获取父窗口位置
    timeWidget* time = new timeWidget(parent);
    time->SetText(text);
    //启动窗口显示和淡出流程
    time->start();
}

void timeWidget::SetText(const QString &text)
{
    ui->label->setText(text);
}

void timeWidget::setOpacity(double opacity)
{
    // 存储当前透明度到成员变量（供 READ 函数使用）
    m_opacity = opacity;
    // 调用 QWidget 的原生函数，真正改变窗口透明度
    // 操作系统会合成窗口的透明效果，产生淡出视觉
    setWindowOpacity(opacity);
}

void timeWidget::start()
{
    // 计算窗口居中位置（相对于父窗口）
    if(parentWidget()){
        // 获取父窗口的矩形区域（位置和大小）
        QRect rect = parentWidget()->geometry();
        move(rect.x() + (rect.width() - width())/2,
             rect.y() + (rect.height() - height())/2);
    }
    else return;
    // 重置窗口透明度为完全不透明（防止之前动画残留透明状态）
    setWindowOpacity(1.0);
    show();
    timer->start(1500);
}

timeWidget::~timeWidget()
{
    delete ui;
}
