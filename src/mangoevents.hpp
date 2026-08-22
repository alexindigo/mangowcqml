#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>
#include <QQmlEngine>
#include <qqmlintegration.h>

#include "mangotypes.hpp"

// Singleton dispatching typed events from mangowc watch streams
// Maintains cached snapshots for late subscribers
class MangoEvents : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    static MangoEvents* instance();
    static MangoEvents* create(QQmlEngine* engine, QJSEngine* scriptEngine);

    // Cached snapshot getters — for late subscribers
    Q_INVOKABLE QVariantList lastClientsSnapshot() const { return m_lastClients; }
    Q_INVOKABLE QVariantList lastMonitorsSnapshot() const { return m_lastMonitors; }
    Q_INVOKABLE QVariantList lastTagsSnapshot() const { return m_lastTags; }
    Q_INVOKABLE QVariantMap lastFocusingClientSnapshot() const { return m_lastFocusingClient; }
    Q_INVOKABLE QString lastKeymodeSnapshot() const { return m_lastKeymode; }
    Q_INVOKABLE QString lastKeyboardLayoutSnapshot() const { return m_lastKeyboardLayout; }

    // Subscribe to watch streams (call after MangoConnection is ready)
    Q_INVOKABLE void subscribeWatchStreams();

signals:
    // Typed signals
    void clientsChanged(const QVariantList& clients);
    void monitorsChanged(const QVariantList& monitors);
    void tagsChanged(const QVariantList& tags);
    void focusingClientChanged(const QVariantMap& client);
    void keymodeChanged(const QString& keymode);
    void keyboardLayoutChanged(const QString& layout);

    // Raw catchall for unhandled messages
    void rawEvent(const QString& name, const QVariant& payload);

private slots:
    void onMessageReceived(const QString& line);

private:
    explicit MangoEvents(QObject* parent = nullptr);
    ~MangoEvents() override;

    void dispatchEvent(const QString& line);
    void handleClients(const QVariant& payload);
    void handleMonitors(const QVariant& payload);
    void handleTags(const QVariant& payload);
    void handleFocusingClient(const QVariant& payload);
    void handleKeymode(const QVariant& payload);
    void handleKeyboardLayout(const QVariant& payload);

    static MangoEvents* s_instance;

    QVariantList m_lastClients;
    QVariantList m_lastMonitors;
    QVariantList m_lastTags;
    QVariantMap m_lastFocusingClient;
    QString m_lastKeymode;
    QString m_lastKeyboardLayout;

    bool m_connectedToConnection = false;
};
