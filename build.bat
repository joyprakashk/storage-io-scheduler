@echo off
echo Storage I/O Scheduler - Build Script
echo.

if not exist build mkdir build
if not exist bin mkdir bin
if not exist benchmarks mkdir benchmarks

echo Compiling source files...
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/Scheduler.cpp -o build/Scheduler.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/FCFS.cpp -o build/FCFS.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/SSTF.cpp -o build/SSTF.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/SCAN.cpp -o build/SCAN.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/CSCAN.cpp -o build/CSCAN.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/Utils.cpp -o build/Utils.o
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -c src/main.cpp -o build/main.o

echo Linking...
g++ build/Scheduler.o build/FCFS.o build/SSTF.o build/SCAN.o build/CSCAN.o build/Utils.o build/main.o -o bin/scheduler.exe

if exist bin/scheduler.exe (
    echo.
    echo Build complete: bin/scheduler.exe
    echo.
    echo Run with: bin\scheduler.exe
) else (
    echo.
    echo Build failed!
)
