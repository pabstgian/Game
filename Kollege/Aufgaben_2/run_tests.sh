#!/usr/bin/env sh
# Baut und startet alle Tests von Übergabe 2. Läuft unter Linux, macOS und Windows mit MSYS2/Git Bash.
# Anderer Compiler: CXX=clang++ ./run_tests.sh
# Vorbild: Kollege/Seil_Haken/run_tests.sh. CsvRows.cpp von dort wird mitgebaut.
cd "$(dirname "$0")" || exit 1

CXX="${CXX:-g++}"
CXXFLAGS="-std=c++17 -Wall -Wextra -pedantic"
VALUES_DIR="../../Vorbereitung/Werte"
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

run_test weapon_test "$VALUES_DIR" Waffen/WeaponLogic.cpp Waffen/Tests/WeaponLogicTest.cpp "$CSV_ROWS"
run_test inventory_test "$VALUES_DIR" Inventar/InventoryLogic.cpp Inventar/Tests/InventoryLogicTest.cpp "$CSV_ROWS"
run_test strings_check ../../Vorbereitung/Texte/Strings_DE.csv Texte/Tests/StringsCheck.cpp "$CSV_ROWS"

if [ "$failed" -eq 0 ]; then
    echo "Alle Tests bestanden."
else
    echo "Es gibt Fehler (siehe oben)."
fi
exit "$failed"
