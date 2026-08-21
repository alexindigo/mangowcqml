#include "mangotagsmodel.hpp"

#include <QJsonArray>
#include <QJsonObject>

MangoTagsModel::MangoTagsModel(QObject* parent) : QAbstractListModel(parent) {
    auto* events = MangoEvents::instance();
    if (events) {
        connect(events, &MangoEvents::tagsChanged, this, &MangoTagsModel::onTagsChanged);
        rebuild(events->lastTagsSnapshot());
    }
}

int MangoTagsModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : m_tags.count();
}

QVariant MangoTagsModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= m_tags.count()) return {};

    const MangoTagInfo& tag = m_tags.at(index.row());

    switch (role) {
    case MonitorRole: return QVariant(); // Not in the tag blob directly
    case TagIndexRole: return tag.index;
    case IsActiveRole: return tag.isActive;
    case IsUrgentRole: return tag.isUrgent;
    case ClientCountRole: return tag.clientCount;
    case FocusedClientRole: return QVariant(); // Not in the tag blob directly
    case TagRole: return QVariant::fromValue(tag);
    default: return {};
    }
}

QHash<int, QByteArray> MangoTagsModel::roleNames() const {
    return {
        {MonitorRole, "monitor"},
        {TagIndexRole, "tagIndex"},
        {IsActiveRole, "isActive"},
        {IsUrgentRole, "isUrgent"},
        {ClientCountRole, "clientCount"},
        {FocusedClientRole, "focusedClient"},
        {TagRole, "tag"},
    };
}

void MangoTagsModel::onTagsChanged(const QVariantList& tags) {
    rebuild(tags);
}

void MangoTagsModel::rebuild(const QVariantList& tags) {
    QList<MangoTagInfo> newTags;
    newTags.reserve(tags.count());

    for (const auto& v : tags) {
        const QVariantMap m = v.toMap();
        MangoTagInfo t;
        t.index = m.value("index").toInt();
        t.isActive = m.value("is_active").toBool();
        t.isUrgent = m.value("is_urgent").toBool();
        t.clientCount = m.value("client_count").toInt();
        t.layout = m.value("layout").toInt();
        newTags.append(t);
    }

    if (newTags.count() != m_tags.count()) {
        beginResetModel();
        m_tags = newTags;
        endResetModel();
        return;
    }

    for (int i = 0; i < newTags.count(); i++) {
        if (newTags[i] != m_tags[i]) {
            m_tags[i] = newTags[i];
            const QModelIndex idx = index(i);
            emit dataChanged(idx, idx, {TagRole, IsActiveRole, IsUrgentRole, ClientCountRole});
        }
    }
}
