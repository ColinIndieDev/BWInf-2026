# Kreuzwortkreuze (Aufgabe 1)

Hier ist der Quellcode + Executable (für Linux) von den Algorithmus zum Lösen der Kreuzwortkreuze durch Backtracking

## Test cases

Wenn das Program im Terminal ausgeführt wird, kommt folgender Output:

![img](img/screenshot.png)

## Dependencies

Es gibt keine Dependencies, jedoch sollte selbstverständlich libc verfügbar sein

## How to build

Für Linux:
```bash
cd Kreuzwortkreuze
./nob
./build/Solver
```

Wenn Windows oder anderes verwendet wird, sollte das `nob` Executable selber gebaut werden mit einem C Compiler (z.B. clang oder gcc)
```bash
cd Kreuzwortkreuze
clang nob.c -o nob
./nob
./build/Solver
```

Da kein Build System verwendet wird stattdessen `nob.h` was man als Build System aber in C bezeichnen kann (nicht wie beispielsweise CMake für cmake),
sollten alle Platformen von selbst unterstützt sein.

> [!NOTE]
> Alternativ habe ich ein Makefile welches auch verwendet werden kann für den Fall

Genaueres zu nob gibt es hier: [https://github.com/tsoding/nob.h](https://github.com/tsoding/nob.h)
