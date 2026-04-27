#ifndef CFRAMELESSWIDGETBASE_H
#define CFRAMELESSWIDGETBASE_H

#include <QWidget>

class CFrameLessWidgetBase : public QWidget
{
    Q_OBJECT
public:
    explicit CFrameLessWidgetBase(QWidget *parent = nullptr);
    ~CFrameLessWidgetBase(){};
protected:
    bool nativeEvent(const QByteArray& eventType, void* message, long* result) override;
private:
    int borderWidth = 8;
    int radius = 6;
signals:

};

#endif // CFRAMELESSWIDGETBASE_H
