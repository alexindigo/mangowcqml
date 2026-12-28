#include "mangojson.hpp"

#include <QJsonDocument>
#include <QJsonObject>
#include <QQmlEngine>

MangoJson* MangoJson::s_instance = nullptr;

MangoJson* MangoJson::instance() {
    return s_instance;
}

MangoJson* MangoJson::create(QQmlEngine* engine, QJSEngine* scriptEngine) {
    Q_UNUSED(scriptEngine);
    if (!s_instance) {
        s_instance = new MangoJson();
        engine->setObjectOwnership(s_instance, QQmlEngine::CppOwnership);
    }
    return s_instance;
}

MangoJson::MangoJson(QObject* parent) : QObject(parent) {}

QVariantMap MangoJson::parse(const QString& json) const {
    const QJsonDocument doc = QJsonDocument::fromJson(json.toUtf8());
    if (doc.isObject()) {
        return doc.object().toVariantMap();
    }
    return {};
}

QString MangoJson::errorOf(const QString& reply) {
    return QJsonDocument::fromJson(reply.toUtf8()).object().value(QLatin1String("error")).toString();
}

QString MangoJson::toCamelCase(const QString& snakeCase) const {
    QString result;
    bool upperNext = false;
    for (const QChar c : snakeCase) {
        if (c == '_') {
            upperNext = true;
        } else if (upperNext) {
            result += c.toUpper();
            upperNext = false;
        } else {
            result += c;
        }
    }
    return result;
}

QString MangoJson::toSnakeCase(const QString& camelCase) const {
    QString result;
    for (const QChar c : camelCase) {
        if (c.isUpper()) {
            result += '_';
            result += c.toLower();
        } else {
            result += c;
        }
    }
    return result;
}
