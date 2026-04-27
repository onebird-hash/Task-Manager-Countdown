#include "user_picture_save.h"
#include <QDir>
#include <QFile>
#include <QPixmap>
#include <QSettings>
#include <QSet>
#include <QStandardPaths>
#include <QImage>
#include <QImageReader>
#include <QDebug>
#include <QUuid>

User_Picture_Save& User_Picture_Save::instance()
{
    static User_Picture_Save manager;
    return manager;
}

User_Picture_Save::User_Picture_Save(QObject *parent) : QObject(parent)
{
    QDir dir(getSavePath());
    if(!dir.exists())
        dir.mkpath(".");

    QString iniPath = getConfigFilePath();
    QSettings settings(iniPath, QSettings::IniFormat);  // 明确指定 IniFormat
    QString lastPath = settings.value("images/path").toString();

    if(!lastPath.isEmpty() && QFile::exists(lastPath))
        save_path = lastPath;
    else
    {
        save_path.clear();
        settings.remove("images/path");
    }
}

QString User_Picture_Save::getConfigFilePath() const
{
    // 使用 QStandardPaths 获取应用的配置目录（保证可写）
    // 例如 Linux: ~/.config/MyApp, Windows: C:/Users/xxx/AppData/Local/MyApp
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir dir(configDir);
    if (!dir.exists()) dir.mkpath(".");
    // 返回 .ini 文件路径
    return configDir + "/config.ini";
}

QString User_Picture_Save::generateFileName() const
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces) + ".png";
}

QString User_Picture_Save::getSavePath() const
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return path + "/images";
}

QString User_Picture_Save::savePath(const QString &path)
{
    if(path.isEmpty())return QString();
    QImageReader reader(path);
    QImage image = reader.read();
    if(image.isNull())
    {
        qWarning() << "读取图片路径失败:" << path;
        return QString();
    }
    QImage scaledImage = image.scaled(128,128,Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QString destPath =  getSavePath() + "/" + generateFileName();

    if(!scaledImage.save(destPath, "PNG"))
    {
        qWarning() << "读取图片路径失败:" << path;
        return QString();
    }

    save_path = destPath;
    QString iniPath = getConfigFilePath();
    QSettings settings(iniPath, QSettings::IniFormat);
    settings.setValue("images/path", destPath);
    settings.sync();

    emit sendChanged(destPath);
    return destPath;
}

QString User_Picture_Save::currentPath() const
{
    return save_path;
}

QPixmap User_Picture_Save::currentPixmap() const
{
    if(save_path.isEmpty() || !QFile::exists(save_path))
    {
        return QPixmap();
    }
    return QPixmap(save_path);
}
