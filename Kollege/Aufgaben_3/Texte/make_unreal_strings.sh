#!/usr/bin/env sh
# Baut MakeUnrealStrings und erzeugt Vorbereitung/Texte/Strings_DE_Unreal.csv neu aus Strings_DE.csv.
# Nach jeder Änderung an Strings_DE.csv laufen lassen. Danach ./run_tests.sh (prüft, ob alles passt).
# Läuft unter Linux, macOS und Windows mit MSYS2/Git Bash. Anderer Compiler: CXX=clang++ ./make_unreal_strings.sh
cd "$(dirname "$0")/.." || exit 1

CXX="${CXX:-g++}"
mkdir -p build
$CXX -std=c++17 -Wall -Wextra -pedantic Texte/MakeUnrealStrings.cpp Texte/UnrealStrings.cpp ../Seil_Haken/CsvRows.cpp \
    -o build/make_unreal_strings || exit 1
./build/make_unreal_strings ../../Vorbereitung/Texte/Strings_DE.csv ../../Vorbereitung/Texte/Strings_DE_Unreal.csv
