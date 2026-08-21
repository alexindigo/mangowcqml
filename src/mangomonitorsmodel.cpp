#include "mangomonitorsmodel.hpp"

#include <QJsonArray>
#include <QJsonObject>

MangoMonitorsModel::MangoMonitorsModel(QObject* parent) : QAbstractListModel(parent) {
    auto* events = MangoEvents::instance();
    if (events) {
        connect(events, &MangoEvents::monitorsChanged, this, &MangoMonitorsModel::onMonitorsChanged);
        rebuild(events->lastMonitorsSnapshot());
    }
}

int MangoMonitorsModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : m_monitors.count();
}

QVariant MangoMonitorsModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= m_monitors.count()) return {};

    const MangoMonitor& monitor = m_monitors.at(index.row());

    switch (role) {
    case NameRole: return monitor.name;
    case ActiveRole: return monitor.active;
    case IsHdrRole: return monitor.isHdr;
    case IsVrrRole: return monitor.isVrr;
    case XRole: return monitor.x;
    case YRole: return monitor.y;
    case WidthRole: return monitor.width;
    case HeightRole: return monitor.height;
    case ScaleRole: return monitor.scale;
    case LayoutIndexRole: return monitor.layoutIndex;
    case LayoutSymbolRole: return monitor.layoutSymbol;
    case LastOpenSurfaceRole: return monitor.lastOpenSurface;
    case TagNumRole: return monitor.tagNum;
    case HideClientsRole: return monitor.hideClients;
    case TagsRole: return monitor.tags;
    case ActiveTagsRole: return monitor.activeTags;
    case ActiveClientRole: return monitor.activeClient;
    case KeymodeRole: return monitor.keymode;
    case KeyboardlayoutRole: return monitor.keyboardlayout;
    case MonitorRole: return QVariant::fromValue(monitor);
    default: return {};
    }
}

QHash<int, QByteArray> MangoMonitorsModel::roleNames() const {
    return {
        {NameRole, "name"},
        {ActiveRole, "active"},
        {IsHdrRole, "isHdr"},
        {IsVrrRole, "isVrr"},
        {XRole, "x"},
        {YRole, "y"},
        {WidthRole, "width"},
        {HeightRole, "height"},
        {ScaleRole, "scale"},
        {LayoutIndexRole, "layoutIndex"},
        {LayoutSymbolRole, "layoutSymbol"},
        {LastOpenSurfaceRole, "lastOpenSurface"},
        {TagNumRole, "tagNum"},
        {HideClientsRole, "hideClients"},
        {TagsRole, "tags"},
        {ActiveTagsRole, "activeTags"},
        {ActiveClientRole, "activeClient"},
        {KeymodeRole, "keymode"},
        {KeyboardlayoutRole, "keyboardlayout"},
        {MonitorRole, "monitor"},
    };
}

void MangoMonitorsModel::onMonitorsChanged(const QVariantList& monitors) {
    rebuild(monitors);
}

void MangoMonitorsModel::rebuild(const QVariantList& monitors) {
    QList<MangoMonitor> newMonitors;
    newMonitors.reserve(monitors.count());

    for (const auto& v : monitors) {
        const QVariantMap m = v.toMap();
        MangoMonitor mon;
        mon.name = m.value("name").toString();
        mon.active = m.value("active").toBool();
        mon.isHdr = m.value("is_hdr").toBool();
        mon.isVrr = m.value("is_vrr").toBool();
        mon.x = m.value("x").toInt();
        mon.y = m.value("y").toInt();
        mon.width = m.value("width").toInt();
        mon.height = m.value("height").toInt();
        mon.scale = m.value("scale").toDouble();
        mon.layoutIndex = m.value("layout_index").toInt();
        mon.layoutSymbol = m.value("layout_symbol").toString();
        mon.lastOpenSurface = m.value("last_open_surface").toString();
        mon.tagNum = m.value("tag_num").toInt();
        mon.hideClients = m.value("hide_clients").toBool();
        mon.tags = m.value("tags").toList();
        mon.activeTags = m.value("active_tags").toList();
        mon.activeClient = m.value("active_client").toMap();
        mon.keymode = m.value("keymode").toString();
        mon.keyboardlayout = m.value("keyboardlayout").toString();
        newMonitors.append(mon);
    }

    if (newMonitors.count() != m_monitors.count()) {
        beginResetModel();
        m_monitors = newMonitors;
        endResetModel();
        return;
    }

    for (int i = 0; i < newMonitors.count(); i++) {
        if (newMonitors[i] != m_monitors[i]) {
            m_monitors[i] = newMonitors[i];
            const QModelIndex idx = index(i);
            emit dataChanged(idx, idx, {MonitorRole, ActiveRole, LayoutSymbolRole, KeymodeRole, KeyboardlayoutRole});
        }
    }
}
