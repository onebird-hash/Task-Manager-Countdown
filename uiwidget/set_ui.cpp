#include "set_ui.h"
#include "ui_set_ui.h"
#include "timewidget.h"
#include "user_picture_save.h"
#include "user_massage.h"

#include <QLineEdit>
#include <QPushButton>
#include <QDebug>
#include <QKeySequence>
#include <QMessageBox>
#include <QIcon>
set_UI::set_UI(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::set_UI)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    picturePath = User_Picture_Save::instance().currentPath();
    ui->S_U_name->setMaxLength(10);
    ui->S_U_name->setPlaceholderText("新用户");
    ui->S_U_name->setText(User_Massage::instance().getUserName());
    ui->S_U_word->setMaxLength(24);
    ui->S_U_word->setPlaceholderText("编辑个性签名");
    ui->S_U_word->setText(User_Massage::instance().getUserSignature());
    ui->exit->setIcon(QIcon(":/icon/exit.png"));

    setRadioGroup();
    //QOverload 是 Qt 提供的一个辅助类模板，用来明确指定要使用哪个重载版本
    //QOverload<QAbstractButton*>：告诉编译器“我要选择参数类型为 QAbstractButton* 的那个重载版本”。
    //::of(&QButtonGroup::buttonClicked)：将 buttonClicked 的地址转换为指定的重载类型的成员函数指针。
    //自定义函数指针版本
    //void (QButtonGroup::*signalPtr)(QAbstractButton*) = &QButtonGroup::buttonClicked;
    //connect(radioGroup, signalPtr,this,&set_UI::setMenuColor);
    connect(radioGroup, QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked),this,&set_UI::saveMenuColor);
    connect(ui->lineEdit, &QLineEdit::textChanged, this, &set_UI::chenkWord1);
    connect(ui->lineEdit_2, &QLineEdit::textChanged, this, &set_UI::chenkWord2);
    connect(ui->lineEdit_3, &QLineEdit::textChanged, this, &set_UI::chenkWord3);
    connect(ui->save, &QPushButton::pressed, this, &set_UI::saveAll);
    connect(ui->cancel, &QPushButton::pressed, this, &set_UI::close);
    connect(ui->U_Pic, &set_Pic::sendPath,this, &set_UI::receivePath);
    connect(ui->exit, &QToolButton::released, this, &set_UI::close);
}
//接收用户选择的图片信息
void set_UI::receivePath(QString path)
{
    if(path.isEmpty()) return;
    picturePath = path;
}
//接收用户选择的菜单栏颜色
void set_UI::saveMenuColor(QAbstractButton* button)
{
    MenuColor = button->text();
}


//检查用户输入的快捷键数量
void set_UI::chenkWord1()
{
    if(ui->lineEdit->text() == ui->lineEdit_2->text())
        ui->lineEdit_2->clear();
    else if(ui->lineEdit->text() == ui->lineEdit_3->text())
        ui->lineEdit_3->clear();
}
void set_UI::chenkWord2()
{
    if(ui->lineEdit_2->text() == ui->lineEdit->text())
        ui->lineEdit->clear();
    else if(ui->lineEdit_2->text() == ui->lineEdit_3->text())
        ui->lineEdit_3->clear();
}
void set_UI::chenkWord3()
{
    if(ui->lineEdit_3->text() == ui->lineEdit_2->text())
        ui->lineEdit_2->clear();
    else if(ui->lineEdit_3->text() == ui->lineEdit->text())
        ui->lineEdit->clear();
}
QString set_UI::setKeySequence()
{
    //声明一个 static const QSet<QString> 类型的集合
    //QSet 是 Qt 的哈希集合，查找速度快（平均 O(1)）。用来快速判断一个字符串是否为修饰键。
    static const QSet<QString> modifiers = {"Ctrl", "Shift", "Alt"};
    bool isMod2 = modifiers.contains(ui->lineEdit_2->text());
    bool isMod3 = modifiers.contains(ui->lineEdit_3->text());
    if(!isMod2 && !isMod3){
        return QString("%1+%2, %3").arg(ui->lineEdit->text(), ui->lineEdit_2->text(), ui->lineEdit_3->text());
    }
    if(!isMod2 && isMod3){
        return QString("%1+%2+%3").arg(ui->lineEdit->text(), ui->lineEdit_3->text(), ui->lineEdit_2->text());
    }
    if(isMod2 && !isMod3){
        return QString("%1+%2+%3").arg(ui->lineEdit->text(), ui->lineEdit_2->text(), ui->lineEdit_3->text());
    }
    else
        return QString();
}

void set_UI::setRadioGroup()
{
    radioGroup = new QButtonGroup(this);
    radioGroup->addButton(ui->red);
    radioGroup->addButton(ui->green);
    radioGroup->addButton(ui->grey);
    radioGroup->addButton(ui->blue);
    radioGroup->addButton(ui->white);
}

void set_UI::saveAll()
{
    if(ui->S_U_name->text().isEmpty())
    {
        timeWidget *time = new timeWidget(this);
        time->showMessage("名称不能为空", this);
        return;
    }
    //保存用户名、个性签名、头像图片、菜单栏颜色、专注模式快捷键
    QString name = ui->S_U_name->text();
    User_Massage::instance().saveName(name);
    QString word = ui->S_U_word->text();
    User_Massage::instance().saveSignature(word);
    User_Massage::instance().saveColor(MenuColor);
    QString key = setKeySequence();
    if(key.isEmpty())
    {
        timeWidget *time = new timeWidget(this);
        time->showMessage("不能三个键都为修饰键", this);
        return;
    }
    QString savedPath = User_Picture_Save::instance().savePath(picturePath);
    if(savedPath.isEmpty())
    {
        QMessageBox::warning(this, "错误", "保存头像失败，请检查文件格式或磁盘空间");
        return;
    }
    QKeySequence seq = QKeySequence::fromString(key);
    this->close();
}

set_UI::~set_UI()
{
    delete ui;
}
