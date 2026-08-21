#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include <qqmlintegration.h>

// Value types for mangowc IPC data structures

class MangoTagInfo {
    Q_GADGET
    QML_VALUE_TYPE(mangoTagInfo)
    QML_STRUCTURED_VALUE

    Q_PROPERTY(int index MEMBER index)
    Q_PROPERTY(bool isActive MEMBER isActive)
    Q_PROPERTY(bool isUrgent MEMBER isUrgent)
    Q_PROPERTY(int clientCount MEMBER clientCount)
    Q_PROPERTY(int layout MEMBER layout)

public:
    int index = 0;
    bool isActive = false;
    bool isUrgent = false;
    int clientCount = 0;
    int layout = 0;

    bool operator==(const MangoTagInfo& other) const {
        return index == other.index && isActive == other.isActive && isUrgent == other.isUrgent
            && clientCount == other.clientCount && layout == other.layout;
    }
    bool operator!=(const MangoTagInfo& other) const { return !(*this == other); }
};

class MangoClient {
    Q_GADGET
    QML_VALUE_TYPE(mangoClient)
    QML_STRUCTURED_VALUE

    Q_PROPERTY(int id MEMBER id)
    Q_PROPERTY(int pid MEMBER pid)
    Q_PROPERTY(QString title MEMBER title)
    Q_PROPERTY(QString appId MEMBER appId)
    Q_PROPERTY(QString monitor MEMBER monitor)
    Q_PROPERTY(QVariantList tags MEMBER tags)
    Q_PROPERTY(bool isXwayland MEMBER isXwayland)
    Q_PROPERTY(bool isSwallowing MEMBER isSwallowing)
    Q_PROPERTY(bool isSwallowedby MEMBER isSwallowedby)
    Q_PROPERTY(bool isGroup MEMBER isGroup)
    Q_PROPERTY(bool isVisible MEMBER isVisible)
    Q_PROPERTY(bool isFocused MEMBER isFocused)
    Q_PROPERTY(bool isFullscreen MEMBER isFullscreen)
    Q_PROPERTY(bool isFloating MEMBER isFloating)
    Q_PROPERTY(bool isMaximized MEMBER isMaximized)
    Q_PROPERTY(bool isGlobal MEMBER isGlobal)
    Q_PROPERTY(bool isUnglobal MEMBER isUnglobal)
    Q_PROPERTY(bool isOverlay MEMBER isOverlay)
    Q_PROPERTY(bool isFakefullscreen MEMBER isFakefullscreen)
    Q_PROPERTY(bool isMinimized MEMBER isMinimized)
    Q_PROPERTY(bool isUrgent MEMBER isUrgent)
    Q_PROPERTY(bool isScratchpad MEMBER isScratchpad)
    Q_PROPERTY(bool isNamedscratchpad MEMBER isNamedscratchpad)
    Q_PROPERTY(int x MEMBER x)
    Q_PROPERTY(int y MEMBER y)
    Q_PROPERTY(int width MEMBER width)
    Q_PROPERTY(int height MEMBER height)
    Q_PROPERTY(double scrollerProportion MEMBER scrollerProportion)

public:
    int id = 0;
    int pid = 0;
    QString title;
    QString appId;
    QString monitor;
    QVariantList tags;
    bool isXwayland = false;
    bool isSwallowing = false;
    bool isSwallowedby = false;
    bool isGroup = false;
    bool isVisible = false;
    bool isFocused = false;
    bool isFullscreen = false;
    bool isFloating = false;
    bool isMaximized = false;
    bool isGlobal = false;
    bool isUnglobal = false;
    bool isOverlay = false;
    bool isFakefullscreen = false;
    bool isMinimized = false;
    bool isUrgent = false;
    bool isScratchpad = false;
    bool isNamedscratchpad = false;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    double scrollerProportion = 0.0;

    bool operator==(const MangoClient& other) const {
        return id == other.id && pid == other.pid && title == other.title && appId == other.appId
            && monitor == other.monitor && isFocused == other.isFocused && isFloating == other.isFloating
            && isFullscreen == other.isFullscreen && isMinimized == other.isMinimized
            && isUrgent == other.isUrgent && x == other.x && y == other.y
            && width == other.width && height == other.height;
    }
    bool operator!=(const MangoClient& other) const { return !(*this == other); }
};

class MangoMonitor {
    Q_GADGET
    QML_VALUE_TYPE(mangoMonitor)
    QML_STRUCTURED_VALUE

    Q_PROPERTY(QString name MEMBER name)
    Q_PROPERTY(bool active MEMBER active)
    Q_PROPERTY(bool isHdr MEMBER isHdr)
    Q_PROPERTY(bool isVrr MEMBER isVrr)
    Q_PROPERTY(int x MEMBER x)
    Q_PROPERTY(int y MEMBER y)
    Q_PROPERTY(int width MEMBER width)
    Q_PROPERTY(int height MEMBER height)
    Q_PROPERTY(double scale MEMBER scale)
    Q_PROPERTY(int layoutIndex MEMBER layoutIndex)
    Q_PROPERTY(QString layoutSymbol MEMBER layoutSymbol)
    Q_PROPERTY(QString lastOpenSurface MEMBER lastOpenSurface)
    Q_PROPERTY(int tagNum MEMBER tagNum)
    Q_PROPERTY(bool hideClients MEMBER hideClients)
    Q_PROPERTY(QVariantList tags MEMBER tags)
    Q_PROPERTY(QVariantList activeTags MEMBER activeTags)
    Q_PROPERTY(QVariantMap activeClient MEMBER activeClient)
    Q_PROPERTY(QString keymode MEMBER keymode)
    Q_PROPERTY(QString keyboardlayout MEMBER keyboardlayout)

public:
    QString name;
    bool active = false;
    bool isHdr = false;
    bool isVrr = false;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    double scale = 1.0;
    int layoutIndex = 0;
    QString layoutSymbol;
    QString lastOpenSurface;
    int tagNum = 0;
    bool hideClients = false;
    QVariantList tags;
    QVariantList activeTags;
    QVariantMap activeClient;
    QString keymode;
    QString keyboardlayout;

    bool operator==(const MangoMonitor& other) const {
        return name == other.name && active == other.active && x == other.x && y == other.y
            && width == other.width && height == other.height && scale == other.scale
            && layoutIndex == other.layoutIndex && layoutSymbol == other.layoutSymbol
            && keymode == other.keymode && keyboardlayout == other.keyboardlayout;
    }
    bool operator!=(const MangoMonitor& other) const { return !(*this == other); }
};

class MangoLayout {
    Q_GADGET
    QML_VALUE_TYPE(mangoLayout)
    QML_STRUCTURED_VALUE

    Q_PROPERTY(QString symbol MEMBER symbol)
    Q_PROPERTY(QString name MEMBER name)

public:
    QString symbol;
    QString name;

    bool operator==(const MangoLayout& other) const {
        return symbol == other.symbol && name == other.name;
    }
    bool operator!=(const MangoLayout& other) const { return !(*this == other); }
};
