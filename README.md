# mangowcqml

A Qt6/QML module providing complete IPC access to the [mangowc](https://github.com/DreamMaoMao/mangowc) Wayland compositor via its `mmsg` JSON-over-socket protocol.

## QML API

```qml
import Mango

// Singletons
MangoState.focusedWindowTitle       // string, reactive
MangoState.activeOutputName         // string, reactive
MangoState.windowCount              // int, reactive

MangoWindows { }                    // QAbstractListModel (all-clients)
MangoMonitors { }                   // QAbstractListModel (all-monitors)
MangoTags { }                       // QAbstractListModel (all-tags)

// Actions
MangoActions.focusWindow(42)        // returns MangoPendingReply
MangoActions.setTag("DP-1", 3)     // returns MangoPendingReply
MangoActions.spawn("foot")          // returns MangoPendingReply
MangoActions.dispatch("tag", "1")   // returns MangoPendingReply

// Events
Connections {
  target: MangoEvents
  function onClientsChanged() { ... }
  function onRawEvent(name, payload) { ... }
}
```

## Build

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Test

```sh
ctest --test-dir build --output-on-failure
```

The tests use a stand-in for the mangowc socket. `-DBUILD_TESTING=OFF` leaves them out.

## Install

```sh
cmake --install build --prefix /usr
```

## License

LGPL-3.0. See [LICENSE](LICENSE) and [LICENSE-GPL](LICENSE-GPL).

## Credits

Architecture follows [niriqml](https://github.com/alexindigo/niriqml)'s pattern.
IPC surface from [mangowc](https://github.com/DreamMaoMao/mangowc).
See [CREDITS.md](CREDITS.md) for attribution.
