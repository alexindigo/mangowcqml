#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <QQmlEngine>
#include <qqmlintegration.h>

#include "mangopendingreply.hpp"

// Singleton providing read operations (get queries with timeout)
class MangoRequests : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    static MangoRequests* instance();
    static MangoRequests* create(QQmlEngine* engine, QJSEngine* scriptEngine);

    // One-shot queries (get verb)
    Q_INVOKABLE MangoPendingReply* get(const QString& verb, const QString& args = {});
    Q_INVOKABLE MangoPendingReply* getVersion();
    Q_INVOKABLE MangoPendingReply* getClients();
    Q_INVOKABLE MangoPendingReply* getMonitors();
    Q_INVOKABLE MangoPendingReply* getTags();
    Q_INVOKABLE MangoPendingReply* getLayouts();
    Q_INVOKABLE MangoPendingReply* getCursorPos();
    Q_INVOKABLE MangoPendingReply* getFocusingClient();

    // Raw escape hatch
    Q_INVOKABLE MangoPendingReply* sendRaw(const QString& command);

private:
    explicit MangoRequests(QObject* parent = nullptr);

    MangoPendingReply* doQuery(const QString& verb, const QString& args);

    static MangoRequests* s_instance;
};
