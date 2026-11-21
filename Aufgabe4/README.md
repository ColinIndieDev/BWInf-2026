# Petanque (Aufgabe 4)

Hier ist der Quellcode + Executable (voraussichtlich für X11 Linux) von
der Aufgabe 4 für das Computer Petanque Spiel.

> [!IMPORTANT]
> Bitte erwartet nicht, dass das Bauen und auch selbst das Executable einwandfrei funktionieren wird.
> Ich selbst verwende Gentoo Linux auf X11 und OpenRC - deshalb weiß ich nicht, wie sich alles
> in anderen Umgebungen verhält. Ich hoffe selbstverständlich auf das beste. Sonst ist der Quellcode ja hier
> und im folgenden auch paar Ausschnitte vom Spiel als Screenshots

## Screenshots

![img](img/screenshot0.png)

![img](img/screenshot1.png)

## Steuerung

[R] Neues Spiel starten (bei Spielende)

[LMB] Wählt ein Startwurffeld am Rand

## Regeln

13x13 Spielfeld

Wurf:
- Bedingung: Startfeld muss am Rand sein
1. 0-5 Felder Flugbahn in Richtung des Ziels (wird automatisch gewählt)
2. 0-1 Felder orthogonal/in Richtung waagerecht zum Ziel (wenn auf der gleichen X-Achse, zufällige Richtung nach links oder rechts)

Wenn eine andere Kugel bereits auf dem Landefeld des Wurfs befindet, wird sie in Wurfrichtung verschoben usw.

Es gibt 10 Runden (= 5 Züge jeder). Am Ende wird ausgewertet, wer die meisten Kugeln neben den Ziel hat (links, rechts, oben oder unten daneben).
Wenn keiner eine Kugel dort hat oder gleich viele, gibt es eine + 10 Verlängerung bis einer gewinnt oder es zu einem Untentschieden kommt.


Wenn eine Kugel genau auf das Ziel landet, ist es unentschieden.

## Dependencies

[https://github.com/ColinIndieDev/CPL](https://github.com/ColinIndieDev/CPL)

[https://github.com/ColinIndieDev/ColinDev-C-Projects/tree/main/cpstd](https://github.com/ColinIndieDev/ColinDev-C-Projects/tree/main/cpstd)

(CPL Dependencies)

[https://github.com/glfw/glfw](https://github.com/glfw/glfw)

[https://github.com/dav1dde/glad](https://github.com/dav1dde/glad)

[https://github.com/nothings/stb](https://github.com/nothings/stb)

[https://github.com/aseprite/freetype2](https://github.com/aseprite/freetype2)

[https://github.com/mackron/miniaudio](https://github.com/mackron/miniaudio)

[https://github.com/zpl-c/enet](https://github.com/zpl-c/enet)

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

Es wird außerdem kein Build System verwendet wird stattdessen `nob.h` was man als Build System aber in C bezeichnen kann (nicht wie beispielsweise CMake für cmake).

> [!NOTE]
> Alternativ habe ich ein Makefile welches auch verwendet werden kann für den Fall

Genaueres zu nob gibt es hier: [https://github.com/tsoding/nob.h](https://github.com/tsoding/nob.h)

Aufgrund der Dependencies (enet und miniaudio) ist das Executable leider nicht statically linked!
