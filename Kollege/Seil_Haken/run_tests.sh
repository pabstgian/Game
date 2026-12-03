#!/usr/bin/env sh
# Baut und startet alle Tests. Läuft unter Linux, macOS und Windows mit MSYS2/Git Bash.
# Anderer Compiler: CXX=clang++ ./run_tests.sh
cd "$(dirname "$0")" || exit 1

CXX="${CXX:-g++}"
CXXFLAGS="-std=c++17 -Wall -Wextra -pedantic"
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

run_test rope_test "" RopeLogic.cpp Tests/RopeLogicTest.cpp
run_test piton_test "" PitonLogic.cpp Tests/PitonLogicTest.cpp
run_test csv_test ../../Vorbereitung/Werte CsvRows.cpp Tests/CsvRowsTest.cpp

if [ "$failed" -eq 0 ]; then
    echo "Alle Tests bestanden."
else
    echo "Es gibt Fehler (siehe oben)."
fi
exit "$failed"
