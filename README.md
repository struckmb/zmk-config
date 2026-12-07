# ZMK Userspace

Dieser Userspace enthält die gemeinsamen Tastaturbelegungen für **Corne**,
**Toucan** und **Toucan2**. Die Builds für `nice_nano_v2` und
`seeeduino_xiao_ble` sind in [`build.yaml`](build.yaml) beschrieben. Die
Belegungen sind in `config/common.keymap` und `config/common.keymap.h`
zusammengefasst; die Tastatur-Keymaps binden diese gemeinsame Konfiguration
ein.

## Grundebenen

`NOTED` und `QWERT` sind die beiden auswählbaren Buchstabenebenen. Die
Darstellung zeigt die ausgegebenen Zeichen auf einem deutschen Tastaturlayout.
In der mittleren Buchstabenreihe sind die Tasten zusätzlich Mod-Taps: Tippen
sendet den Buchstaben, Halten aktiviert den angegebenen Modifier.

### NOTED

![NOTED-Belegung](images/noted.svg)

### QWERT

![QWERT-Belegung](images/qwert.svg)

Auf beiden Grundebenen aktiviert die linke Escape-Taste beim Halten `SYMB`.
Die Daumentasten aktivieren beim Halten `NAVI` oder `NUMS`; die mittlere linke
Daumentaste sendet Enter beim Tippen und Ctrl beim Halten.

## Weitere Ebenen

### MAC – Umschaltebene

![MAC-Belegung](images/mac.svg)

`MAC` ist über die Konfigurationsebene umschaltbar. Die Ebene ist ansonsten
transparent; die mittlere linke Daumentaste sendet Enter beim Tippen und GUI
beim Halten.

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
Systemfunktionen sowie die Auswahl von `NOTED` oder `QWERT` und das Umschalten
von `MAC`.

## Diagramme und Verhalten

Die Grafiken zeigen links außen nach innen und rechts innen nach außen. Die
Daumentasten sind in logischer Reihenfolge dargestellt; ihre physische
Anordnung kann je nach Tastatur abweichen. Gestrichelte graue Tasten sind
transparent und lassen die darunterliegende Ebene durchscheinen. Gestrichelte
orange Tasten haben keine Funktion. Hinweise in den Tasten beschreiben
Tap-Hold-Verhalten.

- `&lt LAYER KEY`: Tippen sendet `KEY`, Halten aktiviert `LAYER`.
- `&mt MOD KEY`: Tippen sendet `KEY`, Halten aktiviert `MOD`.
- `&mo LAYER`: Aktiviert die Ebene, solange die Taste gehalten wird.
- `&tog LAYER`: Schaltet die Ebene ein oder aus.

Die SVGs werden mit `python3 scripts/render_keymap_svgs.py` erzeugt. Wenn sich
die Belegungen in `config/common.keymap.h` ändern, müssen die Diagrammdaten im
Generator entsprechend aktualisiert werden.
