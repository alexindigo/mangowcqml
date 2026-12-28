#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <QVariantMap>
#include <QQmlEngine>
#include <qqmlintegration.h>

// JSON parsing helpers for mangowc IPC
// Handles snake_case ↔ camelCase conversion and value type parsing
class MangoJson : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    static MangoJson* instance();
    static MangoJson* create(QQmlEngine* engine, QJSEngine* scriptEngine);

    // Parse a JSON blob into a QVariantMap
    Q_INVOKABLE QVariantMap parse(const QString& json) const;

    // Convert snake_case to camelCase
    Q_INVOKABLE QString toCamelCase(const QString& snakeCase) const;

    // Convert camelCase to snake_case
    Q_INVOKABLE QString toSnakeCase(const QString& camelCase) const;

    // The text of mangowc's {"error":"..."} answer, empty for any other reply
    static QString errorOf(const QString& reply);

private:
    explicit MangoJson(QObject* parent = nullptr);

    static MangoJson* s_instance;
};
