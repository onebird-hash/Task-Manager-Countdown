#include "mainwidget.h"
#include "ui_mainwidget.h"
#include "set_ui.h"
#include "exit_ui.h"
#include "user_massage.h"
#include <QGraphicsDropShadowEffect>
#include <QAbstractAnimation>
#include <QPropertyAnimation>

MainWidget::MainWidget(QWidget *parent)
    : CFrameLessWidgetBase(parent)
    , ui(new Ui::MainWidget)
{
    ui->setupUi(this);
//    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setUser();
    setUI();

    connect(ui->newfile, &QToolButton::released, ui->treeView,&Task_View::receivedNewFile);
    connect(ui->sort, &QToolButton::released, ui->treeView, &Task_View::receivedTimeSort);
    connect(ui->min, &QToolButton::released, this, &MainWidget::showMinimized);

    connect(ui->set, &QToolButton::released, this, [=]()
    {
        set_UI s_ui(this);
        s_ui.adjustSize();
        s_ui.move(geometry().center() - s_ui.rect().center());
        s_ui.exec();
    });
    connect(ui->exit, &QToolButton::released, this, [=]()
    {
        MyExit e(this);
        // 确保对话框尺寸已确定
        e.adjustSize();   // 或 dlg.resize(400, 300);
        // 居中计算
        e.move(geometry().center() - e.rect().center());
        connect(&e, &MyExit::sendMin, this, &MainWidget::showMinimized);
        connect(&e, &MyExit::sendExit, this, &MainWidget::close);
        e.exec();
    });

    QLayout *oldLayout = layout();
        if (oldLayout) {
            delete oldLayout;
    }
    // 创建新布局，并设置外边距（例如阴影模糊半径 = 15）
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(6, 6, 6, 6);   // 四周留出 6 像素给阴影

    // 为内层控件添加阴影（或直接使用 QGraphicsDropShadowEffect）
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect;
    shadow->setBlurRadius(15);
    shadow->setOffset(0, 0);
    shadow->setColor(QColor(0, 0, 0, 100));
    ui->widget->setGraphicsEffect(shadow);
    mainLayout->addWidget(ui->widget);
    setLayout(mainLayout);


}

void MainWidget::enterEvent(QEnterEvent *event) {
    // 当鼠标进入那留下的 2px 感应区时，滑出窗口
    QScreen *screen = QGuiApplication::screenAt(QCursor::pos());
    QRect screenRect = screen->availableGeometry();
    int shadowMargin = 6;

    // 如果当前处于隐藏状态（以顶端为例）
    if (this->y() < screenRect.top()) {
        QPropertyAnimation *anim = new QPropertyAnimation(this, "pos");
        anim->setDuration(200);
        // 回到贴边但不越界的位置
        anim->setEndValue(QPoint(this->x(), screenRect.top() - shadowMargin));
        anim->start(QAbstractAnimation::DeleteWhenStopped);
    }
    CFrameLessWidgetBase::enterEvent(event);
}

void MainWidget::leaveEvent(QEvent *event) {
    // 当鼠标离开窗口区域，且窗口处于屏幕边缘时，自动缩回去
    QScreen *screen = QGuiApplication::screenAt(QCursor::pos());
    QRect screenRect = screen->availableGeometry();

    // 判断当前窗口是否紧贴边缘
    if (this->y() <= screenRect.top()) {
        QPropertyAnimation *anim = new QPropertyAnimation(this, "pos");
        anim->setDuration(250);
        anim->setStartValue(this->pos());
        anim->setEndValue(QPoint(this->x(), screenRect.top() - this->height() + 2));
        anim->start(QAbstractAnimation::DeleteWhenStopped);
    }
    CFrameLessWidgetBase::leaveEvent(event);
}

void MainWidget::setUI()
{
    ui->set->setIcon(QIcon(":/icon/set.png"));
    ui->set->setAutoRaise(true);
    ui->help->setIcon(QIcon(":/icon/help.png"));
    ui->help->setAutoRaise(true);
    ui->min->setIcon(QIcon(":/icon/min.png"));
    ui->min->setAutoRaise(true);
    ui->max->setIcon(QIcon(":/icon/max.png"));
    ui->max->setAutoRaise(true);
    ui->exit->setIcon(QIcon(":/icon/exit.png"));
    ui->exit->setAutoRaise(true);
    ui->exit->setStyleSheet("QToolButton{border-radius:12px}"
                            "QToolButton:hover{background-color: red}");
    ui->newfile->setIcon(QIcon(":/icon/new.png"));
    ui->newfile->setAutoRaise(true);
    ui->sort->setIcon(QIcon(":/icon/sort.png"));
    ui->sort->setAutoRaise(true);
}

void MainWidget::setUser()
{
    connect(&User_Massage::instance(), &User_Massage::sendName, this, &MainWidget::receivedName);
    connect(&User_Massage::instance(), &User_Massage::sendSignature, this, &MainWidget::receivedSignature);
    ui->u_name->setText(User_Massage::instance().getUserName());
    ui->u_word->setText(User_Massage::instance().getUserSignature());
}

void MainWidget::receivedName(QString &name)
{
    ui->u_name->setText(name);
}
void MainWidget::receivedSignature(QString &signature)
{
    ui->u_word->setText(signature);
}

MainWidget::~MainWidget()
{
    delete ui;
}

