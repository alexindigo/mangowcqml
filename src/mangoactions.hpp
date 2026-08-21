#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <QQmlEngine>
#include <qqmlintegration.h>

#include "mangopendingreply.hpp"

// Singleton providing write operations (dispatch, set_tag, focus, etc.)
class MangoActions : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    static MangoActions* instance();
    static MangoActions* create(QQmlEngine* engine, QJSEngine* scriptEngine);

    // Dispatch a compositor command
    Q_INVOKABLE MangoPendingReply* dispatch(const QString& command, const QStringList& args = {});
    Q_INVOKABLE MangoPendingReply* dispatch(const QString& command, const QVariantMap& args);

    // Convenience wrappers
    Q_INVOKABLE MangoPendingReply* setTag(const QString& outputName, int tagIndex);
    Q_INVOKABLE MangoPendingReply* focusWindow(int windowId);
    Q_INVOKABLE MangoPendingReply* closeWindow(int windowId);
    Q_INVOKABLE MangoPendingReply* spawn(const QString& command);

    // Raw escape hatch
    Q_INVOKABLE MangoPendingReply* sendRaw(const QString& command);

private:
    explicit MangoActions(QObject* parent = nullptr);

    MangoPendingReply* doDispatch(const QString& fullCommand);

    static MangoActions* s_instance;
};
