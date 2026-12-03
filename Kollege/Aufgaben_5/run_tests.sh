#!/usr/bin/env sh
# Baut und startet alle Tests von Übergabe 5. Läuft unter Linux, macOS und Windows mit MSYS2/Git Bash.
# Anderer Compiler: CXX=clang++ ./run_tests.sh
# Vorbild: Kollege/Aufgaben_4/run_tests.sh. Dateien aus früheren Übergaben werden mitgebaut.
cd "$(dirname "$0")" || exit 1

CXX="${CXX:-g++}"
CXXFLAGS="-std=c++17 -Wall -Wextra -pedantic"
VALUES_DIR="../../Vorbereitung/Werte"
TEXTS_DIR="../../Vorbereitung/Texte"
CSV_ROWS="../Seil_Haken/CsvRows.cpp"
PITON_LOGIC="../Seil_Haken/PitonLogic.cpp"
WEAR_LOGIC="../Aufgaben_4/Abnutzung/WearLogic.cpp"
DIFFICULTY_LOGIC="../Aufgaben_3/Schwierigkeit/DifficultyLogic.cpp"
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

run_test fall_test "$VALUES_DIR" Sturz/FallLogic.cpp Sturz/Tests/FallLogicTest.cpp "$PITON_LOGIC" "$WEAR_LOGIC" "$CSV_ROWS"
run_test fixed_rope_test "$VALUES_DIR" Fixseil_Respawn/FixedRopeLogic.cpp Fixseil_Respawn/Tests/FixedRopeLogicTest.cpp "$CSV_ROWS"
run_test respawn_test "" Fixseil_Respawn/RespawnLogic.cpp Fixseil_Respawn/Tests/RespawnLogicTest.cpp
run_test line_test "$VALUES_DIR" Leine/LineLogic.cpp Leine/Tests/LineLogicTest.cpp "$CSV_ROWS"
run_test enemy_test "$VALUES_DIR" Gegner/EnemyLogic.cpp Gegner/Tests/EnemyLogicTest.cpp "$DIFFICULTY_LOGIC" "$CSV_ROWS"
run_test boss_test "$VALUES_DIR $TEXTS_DIR" Endkampf/BossLogic.cpp Endkampf/Tests/BossLogicTest.cpp "$DIFFICULTY_LOGIC" "$CSV_ROWS"
run_test radio_director_test "$TEXTS_DIR" Funk_Regie/RadioDirectorLogic.cpp Funk_Regie/Tests/RadioDirectorLogicTest.cpp "$CSV_ROWS"
run_test photo_test "" Fotos/PhotoLogic.cpp Fotos/Tests/PhotoLogicTest.cpp
run_test weather_test "$VALUES_DIR" Wetter/WeatherDirectorLogic.cpp Wetter/Tests/WeatherDirectorLogicTest.cpp "$DIFFICULTY_LOGIC" "$CSV_ROWS"

if [ "$failed" -eq 0 ]; then
    echo "Alle Tests bestanden."
else
    echo "Es gibt Fehler (siehe oben)."
fi
exit "$failed"
