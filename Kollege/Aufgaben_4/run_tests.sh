#!/usr/bin/env sh
# Baut und startet alle Tests von Übergabe 4. Läuft unter Linux, macOS und Windows mit MSYS2/Git Bash.
# Anderer Compiler: CXX=clang++ ./run_tests.sh
# Vorbild: Kollege/Aufgaben_3/run_tests.sh. CsvRows.cpp aus Kollege/Seil_Haken wird mitgebaut.
cd "$(dirname "$0")" || exit 1

CXX="${CXX:-g++}"
CXXFLAGS="-std=c++17 -Wall -Wextra -pedantic"
VALUES_DIR="../../Vorbereitung/Werte"
CSV_ROWS="../Seil_Haken/CsvRows.cpp"
WEAPON_LOGIC="../Aufgaben_2/Waffen/WeaponLogic.cpp"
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

run_test wear_test "$VALUES_DIR" Abnutzung/WearLogic.cpp Abnutzung/Tests/WearLogicTest.cpp "$CSV_ROWS" "$WEAPON_LOGIC"
run_test crafting_test "$VALUES_DIR" Herstellen/CraftingLogic.cpp Herstellen/Tests/CraftingLogicTest.cpp "$CSV_ROWS"
run_test transfer_test "" Weitergeben/TransferLogic.cpp Weitergeben/Tests/TransferLogicTest.cpp Abnutzung/WearLogic.cpp

if [ "$failed" -eq 0 ]; then
    echo "Alle Tests bestanden."
else
    echo "Es gibt Fehler (siehe oben)."
fi
exit "$failed"
