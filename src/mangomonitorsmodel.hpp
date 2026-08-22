#pragma once

#include <QAbstractListModel>
#include <QVariantList>
#include <qqmlintegration.h>

#include "mangoevents.hpp"
#include "mangotypes.hpp"

// QAbstractListModel for all monitors
class MangoMonitorsModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT

public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        ActiveRole,
        IsHdrRole,
        IsVrrRole,
        XRole,
        YRole,
        WidthRole,
        HeightRole,
        ScaleRole,
        LayoutIndexRole,
        LayoutSymbolRole,
        LastOpenSurfaceRole,
        TagNumRole,
        HideClientsRole,
        TagsRole,
        ActiveTagsRole,
        ActiveClientRole,
        KeymodeRole,
        KeyboardlayoutRole,
        MonitorRole,
    };
    Q_ENUM(Roles)

    explicit MangoMonitorsModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

private slots:
    void onMonitorsChanged(const QVariantList& monitors);

private:
    void rebuild(const QVariantList& monitors);

    QList<MangoMonitor> m_monitors;
};
