# ZMK Userspace

Dieser Userspace enthält die gemeinsamen Tastaturbelegungen für **Corne**,
**Toucan** und **Toucan2**. Die Builds für `nice_nano_v2` und
`seeeduino_xiao_ble` sind in [`build.yaml`](build.yaml) beschrieben. Die
Belegungen sind in `config/common.keymap` und `config/common.keymap.h`
zusammengefasst; die Tastatur-Keymaps binden diese gemeinsame Konfiguration
ein.

## Gemeinsame Keymap und Board-Layouts

Alle Ebenen werden über `BOARD_LAYOUT(...)` aufgebaut. Das Makro trennt die
logische Belegung von der physischen Tastenanzahl des Boards:

- `LAYOUT_42` ist der Standard für 3x6+3 mit äußeren Spalten.
- `LAYOUT_36` nutzt 3x5+3 und lässt die äußeren Spalten weg.

`BOARD_LAYOUT` ist standardmäßig auf `LAYOUT_42` gesetzt. Für ein 36-Tasten-
Board kann es vor dem Einbinden von `common.keymap` überschrieben werden:

```dts
#define BOARD_LAYOUT LAYOUT_36
#include "common.keymap"
```

Für eine vollständig eigene Keymap kann `CUSTOM_KEYMAP` gesetzt werden. Dann
stellt `common.keymap` weiterhin die gemeinsamen Behaviors und Makros bereit,
definiert aber keine eigene `keymap`:

```dts
#define CUSTOM_KEYMAP
#include "common.keymap"
```

Die Wrapper-Argumente sind zeilenweise `Ext-TL`, `Top-L`, `Top-R`, `Ext-TR`,
`Ext-ML`, `Mid-L`, `Mid-R`, `Ext-MR`, `Ext-BL`, `Bot-L`, `Bot-R`, `Ext-BR`
und `Daumen`. Die Makros `LAYOUT_42` und `LAYOUT_36` entscheiden, welche dieser
Argumente in die physische Belegung übernommen werden.

## Grundebenen

`NOTED` und `QWERT` sind die beiden auswählbaren Buchstabenebenen. Die
Darstellung zeigt die ausgegebenen Zeichen auf einem deutschen Tastaturlayout.
In der mittleren Buchstabenreihe sind die Tasten als „Timeless Home Row Mods“
eingestellt: Tippen sendet den Buchstaben, Halten aktiviert den angegebenen
Modifier. Sie werden erst nach einer vorausgehenden Taste aktiviert und
reagieren nicht auf beidhändige Modifikator-Kombinationen.

### NOTED

![NOTED-Belegung](images/noted.svg)

### QWERT

![QWERT-Belegung](images/qwert.svg)

Auf beiden Grundebenen aktiviert die linke Escape-Taste beim Halten `SYMB`.
Die Daumentasten aktivieren beim Halten `NAVI` oder `NUMS`; die mittlere linke
Daumentaste sendet Enter beim Tippen und beim Halten normalerweise Ctrl.
Für das konfigurierte Bluetooth-Profil wird beim Halten stattdessen GUI
gesendet.

## Profilabhängige Daumentaste

Das Verhalten `bt_profile_mod` passt den Modifier der mittleren linken Daumentaste
an das aktive Bluetooth-Profil an: Auf den angegebenen Profilen sendet sie GUI
beim Halten, auf allen anderen Ctrl. Beim Tippen sendet sie immer Enter. Es
wird das aktive Profil ausgewertet, nicht allein, welche Geräte verbunden sind.

`default-modifier` und `profile-modifier` stehen am Behavior-Knoten; die
Tap-Taste wird beim Aufruf übergeben, zum Beispiel `&bt_profile_mod RET`.
Die Liste `profile-indices` ist nullbasiert: `<4>` bezeichnet BT-Profil 5.
Weitere Mac-Profile lassen sich ergänzen, zum Beispiel `<3 4>` für die
Profile 4 und 5.

## Home-Row-Mod-Positionen

Die Behaviors `hml` und `hmr` verwenden `KEYS_L` und `KEYS_R`, um zwischen
linken und rechten Handpositionen zu unterscheiden. Die Standardwerte passen
zu 3x6+3 beziehungsweise 42 Tasten:

```dts
#define KEYS_L 0 1 2 3 4 5 12 13 14 15 16 17 24 25 26 27 28 29
#define KEYS_R 6 7 8 9 10 11 18 19 20 21 22 23 30 31 32 33 34 35
```

Für ein anderes Board können diese Makros vor dem Einbinden von
`common.keymap` gesetzt werden. Die Positionen beziehen sich auf die
tatsächliche Reihenfolge der Tasten in der finalen Keymap. Daumentasten sind
absichtlich nicht enthalten.

## Weitere Ebenen

### SYMB – Symbole

![SYMB-Belegung](images/symb.svg)

### NAVI – Navigation und Satzzeichen

![NAVI-Belegung](images/navi.svg)

Die Satzzeichentasten der rechten mittleren Reihe senden `·`, `‚`, `‘` und
`’`; beim Halten aktivieren sie Ctrl, Shift, Alt beziehungsweise GUI.

### NUMS – Zahlen und Funktionstasten

![NUMS-Belegung](images/nums.svg)

### MOUSE – Maussteuerung

![MOUSE-Belegung](images/mouse.svg)

Diese Ebene enthält Mausbewegung, Scrollen und Maustasten. Sie ist im Keymap-
Header als Layer `PNTR` nummeriert und wird im Keymap als `MOUSE` angezeigt.
Die tatsächliche Zeigegeräte-Unterstützung hängt von Tastatur und Firmware-
Konfiguration ab.

### CONF – Konfiguration

![CONF-Belegung](images/conf.svg)

`CONF` bietet Bluetooth- und Ausgangssteuerung, Medien- und Lautstärketasten,
Systemfunktionen sowie die Auswahl von `NOTED` oder `QWERT`.

## Diagramme und Verhalten

Die Grafiken zeigen links außen nach innen und rechts innen nach außen. Die
Daumentasten sind in logischer Reihenfolge dargestellt; ihre physische
Anordnung kann je nach Tastatur abweichen. Die äußeren Spalten und die äußeren
Daumentasten sind optional. Gestrichelte graue Tasten sind transparent oder
haben keine Funktion. Gestrichelte orange Tasten kennzeichnen die optionalen
Positionen. Hinweise in den Tasten beschreiben Tap-Hold-Verhalten.

- `&lt LAYER KEY`: Tippen sendet `KEY`, Halten aktiviert `LAYER`.
- `&mt MOD KEY`: Tippen sendet `KEY`, Halten aktiviert `MOD`.
- `&hml MOD KEY` / `&hmr MOD KEY`: Home Row Mods für die linke beziehungsweise
  rechte Hand mit den konfigurierten Hold-Triggern.
- `&mo LAYER`: Aktiviert die Ebene, solange die Taste gehalten wird.
- `&tog LAYER`: Schaltet die Ebene ein oder aus.

Die SVG-Diagramme liegen unter `images/` und werden bei Änderungen der
Belegungen in `config/common.keymap.h` entsprechend aktualisiert.
