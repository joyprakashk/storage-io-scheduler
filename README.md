# <img src="https://readme-typing-svg.herokuapp.com?font=JetBrains+Mono&size=34&duration=2500&pause=1000&color=00C2FF&center=true&vCenter=true&width=900&lines=Storage+I%2FO+Scheduler;Disk+Scheduling+%26+Benchmarking+Engine;Systems+Programming+%7C+Storage+Optimization" />

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue?style=for-the-badge&logo=cplusplus" />
  <img src="https://img.shields.io/badge/Qt-6.11-green?style=for-the-badge&logo=qt" />
  <img src="https://img.shields.io/badge/CMake-3.30+-red?style=for-the-badge&logo=cmake" />
  <img src="https://img.shields.io/badge/GCC-13-orange?style=for-the-badge&logo=gnu" />
  <img src="https://img.shields.io/badge/License-GNU%20GPL%20v2-blueviolet?style=for-the-badge" />
</p>

<p align="center">
  Linux-native storage scheduling simulator and benchmarking utility built for systems engineering, storage optimization analysis, and infrastructure tooling workflows.
</p>

---

# Overview

Storage I/O Scheduler is a modular systems-programming project designed to simulate and benchmark disk scheduling algorithms used in operating systems and storage subsystems.

The project focuses on:

* disk seek optimization
* I/O scheduling analysis
* benchmarking workflows
* systems-level tooling
* infrastructure-oriented software architecture

Unlike academic-only simulators, this project follows a production-style layered architecture with:

* reusable scheduling core
* terminal-native CLI tooling
* Qt6 visualization dashboard
* benchmark analytics
* modular CMake build system

---

# Architecture

```text
┌────────────────────────────────────────────┐
│           Qt6 GUI Visualization            │
│  Graphs • Benchmark Dashboard • Analytics  │
└──────────────────┬─────────────────────────┘
                   │
┌──────────────────▼─────────────────────────┐
│             CLI Interface Layer            │
│ Scriptable • Terminal-native • Automation  │
└──────────────────┬─────────────────────────┘
                   │
┌──────────────────▼─────────────────────────┐
│          Scheduling Engine Core            │
│ FCFS • SSTF • SCAN • C-SCAN • Metrics      │
└────────────────────────────────────────────┘
```

---

# Core Features

## Scheduling Algorithms

* FCFS (First Come First Served)
* SSTF (Shortest Seek Time First)
* SCAN (Elevator Algorithm)
* C-SCAN (Circular SCAN)

## Benchmarking Engine

* Total seek movement analysis
* Average seek length computation
* Optimization score generation
* Execution-time benchmarking

## CLI Tooling

* terminal-native workflow
* batch benchmarking support
* automation-friendly execution
* Linux-style utility interface

## GUI Dashboard

* Qt6 desktop visualization
* seek movement graph rendering
* algorithm comparison tables
* benchmark analytics dashboard

---

# Technology Stack

| Layer         | Stack                   |
| ------------- | ----------------------- |
| Language      | C++17                   |
| GUI Framework | Qt6 Widgets + Qt Charts |
| Build System  | CMake 3.30+             |
| Compiler      | MinGW-w64 GCC 13        |
| Architecture  | Modular Layered Design  |
| Benchmarking  | Custom Metrics Engine   |
| Visualization | Qt Charts               |
| Interface     | CLI + Desktop GUI       |
| Platform      | Windows / Linux / WSL2  |

---

# Project Structure

```text
storage-io-scheduler/
│
├── core/
│   ├── include/
│   └── src/
│
├── cli/
│   └── main.cpp
│
├── gui/
│   ├── MainWindow.cpp
│   ├── BenchmarkWidget.cpp
│   ├── SeekGraphWidget.cpp
│   └── main.cpp
│
├── tests/
├── docs/
├── benchmarks/
│
├── CMakeLists.txt
├── Makefile
├── LICENSE
└── README.md
```

---

# Build Instructions

## Configure

```bash
mkdir build
cd build

cmake .. \
-G "MinGW Makefiles" \
-DCMAKE_PREFIX_PATH="C:/Qt/6.11.1/mingw_64"
```

## Build

```bash
cmake --build .
```

---

# Run

## CLI

```bash
./cli/storage-scheduler
```

## GUI

```bash
./gui/storage-scheduler-gui
```

---

# Sample Benchmark Dataset

```text
Disk Requests:
98 183 37 122 14 124 65 67

Initial Head Position:
53

Disk Size:
200
```

---

# Benchmark Example

```text
==================================================
Storage I/O Scheduler Benchmark
==================================================

Algorithm: SSTF

Seek Sequence:
53 -> 65 -> 67 -> 37 -> 14 -> 98 -> 122 -> 124 -> 183

Total Seek Movement      : 236
Average Seek Length      : 29.50
Optimization Score       : 86/100
Execution Time           : 11.3 us

==================================================
```

---

# Screenshots

## CLI Benchmark Execution

![CLI Main Run](screenshots/cli_main_run.png)

---

## Algorithm Comparison

![CLI Compare All](screenshots/cli_compare_all.png)

---

## Qt6 GUI Dashboard

![GUI Dashboard](screenshots/gui.png)

---

## Build Verification

![Build Output](screenshots/get-ChildItem.png)

---

## Test Suite

![Test Suite](screenshots/test_suite.png)

---

# Engineering Concepts Demonstrated

## Operating Systems

* disk scheduling algorithms
* storage seek optimization
* I/O resource management

## Systems Programming

* modular C++ architecture
* CLI utility development
* benchmarking workflows
* low-level performance analysis

## Software Engineering

* layered architecture
* separation of concerns
* reusable scheduling engine
* production-grade build tooling

## Infrastructure Tooling

* terminal-native workflow
* automation-oriented execution
* metrics-driven analytics
* visualization dashboards

---

# License

GNU General Public License v2.0

See `LICENSE` for details.

---