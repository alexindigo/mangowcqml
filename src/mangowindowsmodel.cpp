#include "mangowindowsmodel.hpp"

#include <QJsonArray>
#include <QJsonObject>

MangoWindowsModel::MangoWindowsModel(QObject* parent) : QAbstractListModel(parent) {
    auto* events = MangoEvents::instance();
    if (events) {
        connect(events, &MangoEvents::clientsChanged, this, &MangoWindowsModel::onClientsChanged);
        // Bootstrap from cached snapshot
        rebuild(events->lastClientsSnapshot());
    }
}

int MangoWindowsModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : m_clients.count();
}

QVariant MangoWindowsModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= m_clients.count()) return {};

    const MangoClient& client = m_clients.at(index.row());

    switch (role) {
    case IdRole: return client.id;
    case PidRole: return client.pid;
    case TitleRole: return client.title;
    case AppIdRole: return client.appId;
    case MonitorRole: return client.monitor;
    case TagsRole: return client.tags;
    case IsFocusedRole: return client.isFocused;
    case IsFloatingRole: return client.isFloating;
    case IsFullscreenRole: return client.isFullscreen;
    case IsMinimizedRole: return client.isMinimized;
    case IsUrgentRole: return client.isUrgent;
    case IsScratchpadRole: return client.isScratchpad;
    case XRole: return client.x;
    case YRole: return client.y;
    case WidthRole: return client.width;
    case HeightRole: return client.height;
    case ClientRole: return QVariant::fromValue(client);
    default: return {};
    }
}

QHash<int, QByteArray> MangoWindowsModel::roleNames() const {
    return {
        {IdRole, "windowId"},
        {PidRole, "pid"},
        {TitleRole, "title"},
        {AppIdRole, "appId"},
        {MonitorRole, "monitor"},
        {TagsRole, "tags"},
        {IsFocusedRole, "isFocused"},
        {IsFloatingRole, "isFloating"},
        {IsFullscreenRole, "isFullscreen"},
        {IsMinimizedRole, "isMinimized"},
        {IsUrgentRole, "isUrgent"},
        {IsScratchpadRole, "isScratchpad"},
        {XRole, "x"},
        {YRole, "y"},
        {WidthRole, "width"},
        {HeightRole, "height"},
        {ClientRole, "client"},
    };
}

void MangoWindowsModel::onClientsChanged(const QVariantList& clients) {
    rebuild(clients);
}

void MangoWindowsModel::rebuild(const QVariantList& clients) {
    // Parse the JSON blobs into MangoClient gadgets
    QList<MangoClient> newClients;
    newClients.reserve(clients.count());

    for (const auto& v : clients) {
        const QVariantMap m = v.toMap();
        MangoClient c;
        c.id = m.value("id").toInt();
        c.pid = m.value("pid").toInt();
        c.title = m.value("title").toString();
        c.appId = m.value("appid").toString();
        c.monitor = m.value("monitor").toString();
        c.tags = m.value("tags").toList();
        c.isXwayland = m.value("is_xwayland").toBool();
        c.isSwallowing = m.value("is_swallowing").toBool();
        c.isSwallowedby = m.value("is_swallowedby").toBool();
        c.isGroup = m.value("is_group").toBool();
        c.isVisible = m.value("is_visible").toBool();
        c.isFocused = m.value("is_focused").toBool();
        c.isFullscreen = m.value("is_fullscreen").toBool();
        c.isFloating = m.value("is_floating").toBool();
        c.isMaximized = m.value("is_maximized").toBool();
        c.isGlobal = m.value("is_global").toBool();
        c.isUnglobal = m.value("is_unglobal").toBool();
        c.isOverlay = m.value("is_overlay").toBool();
        c.isFakefullscreen = m.value("is_fakefullscreen").toBool();
        c.isMinimized = m.value("is_minimized").toBool();
        c.isUrgent = m.value("is_urgent").toBool();
        c.isScratchpad = m.value("is_scratchpad").toBool();
        c.isNamedscratchpad = m.value("is_namedscratchpad").toBool();
        c.x = m.value("x").toInt();
        c.y = m.value("y").toInt();
        c.width = m.value("width").toInt();
        c.height = m.value("height").toInt();
        c.scrollerProportion = m.value("scroller_proportion").toDouble();
        newClients.append(c);
    }

    // Simple diff: if the same set of IDs, do a full reset (mangowc sends full blobs)
    // For a more efficient approach, we'd diff and use begin/endInsert/RemoveRows
    if (newClients.count() != m_clients.count()) {
        beginResetModel();
        m_clients = newClients;
        m_idToRow.clear();
        for (int i = 0; i < m_clients.count(); i++) {
            m_idToRow[m_clients[i].id] = i;
        }
        endResetModel();
        return;
    }

    // Same count — update in place where changed
    for (int i = 0; i < newClients.count(); i++) {
        if (newClients[i] != m_clients[i]) {
            m_clients[i] = newClients[i];
            const QModelIndex idx = index(i);
            emit dataChanged(idx, idx, {ClientRole, IsFocusedRole, IsFloatingRole, IsFullscreenRole,
                                        IsMinimizedRole, IsUrgentRole, XRole, YRole, WidthRole, HeightRole});
        }
    }
}
