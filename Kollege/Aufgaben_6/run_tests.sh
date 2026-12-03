#!/usr/bin/env sh
# Baut und startet alle Tests von Übergabe 6. Läuft unter Linux, macOS und Windows mit MSYS2/Git Bash.
# Anderer Compiler: CXX=clang++ ./run_tests.sh
# Vorbild: Kollege/Aufgaben_4/run_tests.sh. Dateien aus früheren Übergaben werden mitgebaut (nichts aus Aufgaben_5).
cd "$(dirname "$0")" || exit 1

CXX="${CXX:-g++}"
CXXFLAGS="-std=c++17 -Wall -Wextra -pedantic"
VALUES_DIR="../../Vorbereitung/Werte"
TEXTS_DIR="../../Vorbereitung/Texte"
CSV_ROWS="../Seil_Haken/CsvRows.cpp"
PITON_LOGIC="../Seil_Haken/PitonLogic.cpp"
WEAR_LOGIC="../Aufgaben_4/Abnutzung/WearLogic.cpp"
CRAFTING_LOGIC="../Aufgaben_4/Herstellen/CraftingLogic.cpp"
DIFFICULTY_LOGIC="../Aufgaben_3/Schwierigkeit/DifficultyLogic.cpp"
UNREAL_STRINGS="../Aufgaben_3/Texte/UnrealStrings.cpp"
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

run_test daytime_test "" Tageszeit/DayTimeLogic.cpp Tageszeit/Tests/DayTimeLogicTest.cpp
run_test natural_hazard_test "$VALUES_DIR" Naturgefahren/NaturalHazardLogic.cpp Naturgefahren/Tests/NaturalHazardLogicTest.cpp "$WEAR_LOGIC" "$PITON_LOGIC" "$DIFFICULTY_LOGIC" "$CSV_ROWS"
run_test find_test "$VALUES_DIR $TEXTS_DIR" Funde/FindLogic.cpp Funde/Tests/FindLogicTest.cpp "$WEAR_LOGIC" "$UNREAL_STRINGS" "$CSV_ROWS"
run_test camp_test "$VALUES_DIR" Lager/CampLogic.cpp Lager/Tests/CampLogicTest.cpp "$CRAFTING_LOGIC" "$DIFFICULTY_LOGIC" "$CSV_ROWS"
run_test glider_test "$VALUES_DIR" Gleitschirm/GliderLogic.cpp Gleitschirm/Tests/GliderLogicTest.cpp "$CSV_ROWS"
run_test rope_order_test "" Seilreihenfolge/RopeOrderLogic.cpp Seilreihenfolge/Tests/RopeOrderLogicTest.cpp "$PITON_LOGIC"
run_test credits_test "$TEXTS_DIR" Abspann/CreditsLogic.cpp Abspann/Tests/CreditsLogicTest.cpp "$UNREAL_STRINGS" "$CSV_ROWS"

if [ "$failed" -eq 0 ]; then
    echo "Alle Tests bestanden."
else
    echo "Es gibt Fehler (siehe oben)."
fi
exit "$failed"
