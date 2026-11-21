# Flaggenmusterung (Aufgabe 2)

Hier ist der Quellcode + Executable (für Linux) von den Program, welche mithilfe eines Algorithmus ähnliche Flaggen erkennen kann

## Usage

Ich habe es so konzipiert, dass es ein richtiges Program mit Interface ist, welches im Terminal läuft, inder man selber Ländernamen eingeeben kann, wozu die 5 ähnlichsten Flaggen zurückgegeben werden oder man frägt das Program selber über die 10 ähnlichsten Flaggenpaare.

## Dependencies

Es gibt keine Dependencies, jedoch sollte selbstverständlich libc als auch libmath (lm) verfügbar sein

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
