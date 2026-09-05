# Petanque (Aufgabe 4)

Hier ist der Quellcode + Executable (voraussichtlich für X11 Linux) von
der Aufgabe 4 für das Computer Petanque Spiel.

> [!IMPORTANT]
> Bitte erwartet nicht, dass das bauen und auch selbst das Executable einwandfrei funktionieren wird.
> Ich selbst verwende Gentoo Linux auf X11 und OpenRC - deshalb weiß ich nicht, wie sich alles
> in anderen Umgebungen verhält. Ich hoffe selbstverständlich auf das beste. Sonst ist der Quellcode ja hier
> und im folgenden auch paar Ausschnitte vom Spiel als Screenshots

## Screenshots

![img](img/screenshot0.png)

![img](img/screenshot1.png)

## How to build

Wenn kein Linux verwendet wird, ist es meiner Meinung nach keinesfalls empfehlenswert, es selber zu bauen um es auszuführen.
Damit das geht, müssen alle `.a` Dateien in `dependencies/lib` ausgetauscht werden mit kompatiblen Library Dateien (z.B. verwendet
Windows keine `.a` Dateien von Linux). Wenn Linux aber mit Wayland muss nur `libglfw.a` ersetzt werden.

Für Linux (X11 bestenfalls, da `libglfw.a` in `dependencies/lib` extra für X11 nicht Wayland gebaut wurde):
```bash
cd Petanque
./nob
./build/Petanque
```
Es ist übrigens sehr wichtig, dass Petanque ausgeführt ist wenn man im Projekt Ordner ist, da dort direkt auch der `shaders/` folder ist,
welche die Executable braucht für die Grafiken

Aufgrund der Dependencies (enet und miniaudio) ist das Executable leider nicht statically linked!
