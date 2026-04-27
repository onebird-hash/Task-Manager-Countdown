#ifndef HOTKEY_SAVE_H
#define HOTKEY_SAVE_H

#include <QObject>

class HotKey_save : public QObject
{
    Q_OBJECT
public:
    explicit HotKey_save(QObject *parent = nullptr);

signals:

};

#endif // HOTKEY_SAVE_H
