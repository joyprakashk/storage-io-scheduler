# Product Requirements Document (PRD)

## Storage I/O Scheduler

---

## 1. Overview

**Storage I/O Scheduler** is a Linux-native disk scheduling simulator and benchmarking utility designed for storage systems analysis, algorithm optimization, and performance measurement.

This tool is **NOT** a consumer application. It is **B2B infrastructure tooling** for:
- Storage systems engineers
- Kernel developers
- Performance analysts
- Systems programming teams
- Linux infrastructure teams

---

## 2. Problem Statement

Disk scheduling algorithms directly impact storage I/O performance. Understanding seek optimization, head movement patterns, and algorithm efficiency is critical for:
- HDD performance tuning
- Storage system optimization
- Interview preparation for kernel/storage roles
- Learning OS scheduling concepts

Existing tools (iostat, iotop) measure **real-time metrics** but don't **simulate** or **compare** scheduling algorithms in controlled environments.

---

## 3. Target Audience

### Primary
- B.Tech/M.Tech students building systems engineering portfolios
- Storage/kernel internship candidates
- Linux systems engineers learning disk I/O optimization

### Secondary
- Operating systems course instructors
- Storage benchmarking teams

---

## 4. Positioning

This is **infrastructure tooling**, NOT enterprise software.

**Similar in philosophy to:**
- `iostat` (disk I/O statistics)
- `fio` (flexible I/O tester)
- `hdparm` (HDD parameter tuning)
- `iotop` (I/O monitoring)

**CLI-first. Terminal-native. Automation-friendly.**

---

## 5. Core Features

### 5.1 Disk Scheduling Algorithms

#### Required
- **FCFS** (First-Come, First-Served)
- **SSTF** (Shortest Seek Time First)
- **SCAN** (Elevator Algorithm)
- **C-SCAN** (Circular SCAN)

#### Optional Advanced
- **LOOK** (SCAN without edge visits)
- **C-LOOK** (Circular LOOK)

### 5.2 Input Handling
- Manual request queue entry
- Initial head position configuration
- Disk size specification
- Algorithm selection
- Random workload generation

### 5.3 Benchmarking
- Run single algorithm
- Run all algorithms (comparison mode)
- Generate random I/O workloads
- Measure execution time
- Calculate optimization scores

### 5.4 Metrics & Analytics
- Total seek movement
- Average seek length
- Execution time (microseconds)
- Optimization score (0-100)
- Request throughput estimation

### 5.5 Logging
- Timestamped benchmark logs
- Structured output format
- Analytics reports stored in `benchmarks/`

---

## 6. Non-Goals

This project will **NOT** include:
- Web frontend
- GUI application
- REST API
- Database integration
- Cloud deployment
- SaaS features
- Mobile application
- Real disk hardware interaction

---

## 7. User Workflow

### Workflow 1: Single Algorithm Execution
```
$ ./scheduler
Enter disk requests: 98 183 37 122 14 124 65 67
Enter initial head position: 53
Enter disk size: 200
Select algorithm: SSTF

[Output: Seek sequence, metrics, analytics]
```

### Workflow 2: Comparison Mode
```
$ ./scheduler --compare
Enter disk requests: 98 183 37 122 14 124 65 67
Enter initial head position: 53
Enter disk size: 200

[Output: All algorithms compared side-by-side]
```

### Workflow 3: Benchmark Mode
```
$ ./scheduler --benchmark --requests 1000 --runs 10

[Output: Performance analytics across 10 runs with 1000 random requests]
```

---

## 8. Output Format

### Terminal Output Style
- Clean, aligned tables
- Professional separators
- ANSI colors for readability
- ASCII visualization (optional)
- Resembles Linux system tooling output

### Log Output
- Stored in `benchmarks/benchmark_YYYY-MM-DD_HH-MM-SS.log`
- Structured, parsable format
- Timestamped entries

---

## 9. Technical Requirements

### Language
- C++17

### Platform
- Linux (Ubuntu 20.04+)
- WSL2 (Windows)
- Docker

### Dependencies
- Standard Library ONLY
- No external frameworks

### Build System
- Makefile
- Docker

### CI/CD
- GitHub Actions

---

## 10. Success Metrics

### Functional
- All 4 core algorithms implemented correctly
- Accurate seek movement calculation
- Benchmarking produces consistent results
- Logging works reliably

### Non-Functional
- Clean code structure (modular, readable)
- Professional documentation
- Passes all edge case tests
- Compiles without warnings
- Runs on Linux/WSL2/Docker

### Portfolio Impact
- Demonstrates OS scheduling knowledge
- Shows systems programming capability
- Signals storage engineering understanding
- Interview-ready project

---

## 11. Future Enhancements

### Phase 2 (Optional)
- ncurses TUI for live visualization
- ASCII graphs for seek movement
- Multi-threaded benchmarking
- Extended metrics (latency simulation, IOPS estimation)

### Phase 3 (Advanced)
- Comparison with real disk I/O patterns
- Integration with `blktrace` output
- Disk cache simulation
- SSD scheduling analysis

---

## 12. Constraints

### Must
- Remain CLI-first
- Use only C++ standard library
- Work on Linux natively
- Generate production-quality output

### Must NOT
- Add GUI frameworks
- Require heavy dependencies
- Become a web application
- Interact with real hardware

---

## 13. Timeline

| Phase | Deliverable | Status |
|-------|-------------|--------|
| 1 | Project structure + documentation | ✅ |
| 2 | FCFS implementation | Pending |
| 3 | SSTF implementation | Pending |
| 4 | SCAN implementation | Pending |
| 5 | C-SCAN implementation | Pending |
| 6 | Benchmarking system | Pending |
| 7 | Logging system | Pending |
| 8 | Testing suite | Pending |
| 9 | Docker + CI/CD | Pending |
| 10 | Documentation finalization | Pending |

---

**Document Version:** 1.0  
**Last Updated:** 2025-06-09  
**Owner:** Storage I/O Scheduler Project
