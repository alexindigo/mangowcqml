#pragma once

#include <QObject>
#include <QString>
#include <QQmlEngine>
#include <qqmlintegration.h>

#include "mangoevents.hpp"

// Singleton providing derived global state from mango events
class MangoState : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(QString focusedWindowTitle READ focusedWindowTitle NOTIFY focusedWindowChanged)
    Q_PROPERTY(QString focusedWindowAppId READ focusedWindowAppId NOTIFY focusedWindowChanged)
    Q_PROPERTY(int focusedWindowId READ focusedWindowId NOTIFY focusedWindowChanged)
    Q_PROPERTY(QString activeOutputName READ activeOutputName NOTIFY activeOutputChanged)
    Q_PROPERTY(int windowCount READ windowCount NOTIFY windowCountChanged)
    Q_PROPERTY(int monitorCount READ monitorCount NOTIFY monitorCountChanged)

public:
    static MangoState* instance();
    static MangoState* create(QQmlEngine* engine, QJSEngine* scriptEngine);

    QString focusedWindowTitle() const;
    QString focusedWindowAppId() const;
    int focusedWindowId() const;
    QString activeOutputName() const;
    int windowCount() const;
    int monitorCount() const;

signals:
    void focusedWindowChanged();
    void activeOutputChanged();
    void windowCountChanged();
    void monitorCountChanged();

private slots:
    void onFocusingClientChanged(const QVariantMap& client);
    void onMonitorsChanged(const QVariantList& monitors);
    void onClientsChanged(const QVariantList& clients);

private:
    explicit MangoState(QObject* parent = nullptr);

    static MangoState* s_instance;

    QString m_focusedWindowTitle;
    QString m_focusedWindowAppId;
    int m_focusedWindowId = -1;
    QString m_activeOutputName;
    int m_windowCount = 0;
    int m_monitorCount = 0;
};
