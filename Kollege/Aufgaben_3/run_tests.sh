#!/usr/bin/env sh
# Baut und startet alle Tests von Übergabe 3. Läuft unter Linux, macOS und Windows mit MSYS2/Git Bash.
# Anderer Compiler: CXX=clang++ ./run_tests.sh
# Vorbild: Kollege/Seil_Haken/run_tests.sh. CsvRows.cpp von dort wird mitgebaut.
cd "$(dirname "$0")" || exit 1

CXX="${CXX:-g++}"
CXXFLAGS="-std=c++17 -Wall -Wextra -pedantic"
VALUES_DIR="../../Vorbereitung/Werte"
TEXTS_DIR="../../Vorbereitung/Texte"
CSV_ROWS="../Seil_Haken/CsvRows.cpp"
mkdir -p build

failed=0

# $1 = Name der Test-Datei, $2 = Argument für den Test, Rest = Quelldateien
run_test() {
    name="$1"
    arg="$2"
    shift 2
    echo "---- $name ----"
    if $CXX $CXXFLAGS "$@" -o "build/$name"; then
        "./build/$name" $arg || failed=1
    else
        echo "Kompilieren fehlgeschlagen: $name"
        failed=1
    fi
}

run_test difficulty_test "$VALUES_DIR" Schwierigkeit/DifficultyLogic.cpp Schwierigkeit/Tests/DifficultyLogicTest.cpp "$CSV_ROWS"
run_test voice_test "$VALUES_DIR" Funk/VoiceLogic.cpp Funk/Tests/VoiceLogicTest.cpp "$CSV_ROWS"
run_test cold_test "$VALUES_DIR" Kaelte/ColdLogic.cpp Kaelte/Tests/ColdLogicTest.cpp "$CSV_ROWS"
run_test unreal_strings_test "$TEXTS_DIR" Texte/UnrealStrings.cpp Texte/Tests/UnrealStringsTest.cpp "$CSV_ROWS"

# Das Programm, das Strings_DE_Unreal.csv erzeugt, nur bauen (nicht starten, es würde die Datei schreiben)
echo "---- make_unreal_strings (nur bauen) ----"
if ! $CXX $CXXFLAGS Texte/MakeUnrealStrings.cpp Texte/UnrealStrings.cpp "$CSV_ROWS" -o build/make_unreal_strings; then
    echo "Kompilieren fehlgeschlagen: make_unreal_strings"
    failed=1
fi

if [ "$failed" -eq 0 ]; then
    echo "Alle Tests bestanden."
else
    echo "Es gibt Fehler (siehe oben)."
fi
exit "$failed"
