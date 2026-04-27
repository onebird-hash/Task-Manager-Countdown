#include "user_massage.h"

User_Massage& User_Massage::instance()
{
    static User_Massage manager;
    return manager;
}

User_Massage::User_Massage(QObject *parent) : QObject(parent)
{
    QString iniPath = getConfigFilePath();
    QSettings settings(iniPath, QSettings::IniFormat);
    u_name = settings.value("profile/name").toString();
    u_word = settings.value("profile/signature").toString();
    u_color = settings.value("profile/color").toString();
}

void User_Massage::save()
{
    QString iniPath = getConfigFilePath();
    QSettings settings(iniPath, QSettings::IniFormat);
    settings.setValue("profile/name", u_name);
    settings.setValue("profile/signature", u_word);
    settings.setValue("profile/color", u_color);
    settings.sync();
}

void User_Massage::saveName(const QString &name)
{
    if(name.isEmpty() || u_name == name) return;
    u_name = name;
    save();
    emit sendName(u_name);
}

void User_Massage::saveSignature(const QString &signature)
{
    if(signature.isEmpty() || u_word == signature) return;
    u_word = signature;
    save();
    emit sendSignature(u_word);
}

void User_Massage::saveColor(const QString &color)
{
    if(color.isEmpty() || u_color == color) return;
    u_color= color;
    save();
    emit sendColor(u_color);
}

QString User_Massage::getConfigFilePath() const
{
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir dir(configDir);
    if(!dir.exists()) dir.mkpath(".");
    return configDir + "/config.ini";
}


QString User_Massage::getUserName() const
{
    return u_name;
}

QString User_Massage::getUserSignature() const
{
    return u_word;
}

QString User_Massage::getUserColor() const
{
    return u_color;
}
