# Architecture

## Storage I/O Scheduler - System Design

---

## 1. Design Philosophy

The Storage I/O Scheduler follows **Unix philosophy**:
- Do one thing well (disk scheduling simulation)
- Plain text output (parseable, pipeable)
- Composable with other tools
- Minimal dependencies

**Engineering Principles:**
- Separation of concerns
- Interface-implementation decoupling
- Polymorphic algorithm selection
- Metrics-driven analysis

---

## 2. High-Level Architecture

```
┌─────────────────────────────────────────────────────┐
│                   User (Terminal)                    │
└──────────────────────┬──────────────────────────────┘
                       │
                       ▼
┌─────────────────────────────────────────────────────┐
│                 CLI Interface Layer                  │
│              (main.cpp - Entry Point)                │
│  • Input handling                                    │
│  • Algorithm selection                               │
│  • Output formatting                                 │
└──────────────────────┬──────────────────────────────┘
                       │
                       ▼
┌─────────────────────────────────────────────────────┐
│              Algorithm Abstraction Layer             │
│            (Scheduler.h - Base Class)                │
│  • Common interface                                  │
│  • Metrics calculation                               │
│  • Polymorphic dispatch                              │
└──────────────────────┬──────────────────────────────┘
                       │
        ┌──────────────┼──────────────┐
        │              │              │
        ▼              ▼              ▼
   ┌────────┐     ┌────────┐    ┌────────┐
   │  FCFS  │     │  SSTF  │    │  SCAN  │
   └────────┘     └────────┘    └────────┘
        │              │              │
        └──────────────┼──────────────┘
                       │
                       ▼
┌─────────────────────────────────────────────────────┐
│                  Utility Layer                       │
│              (Utils.h - Helpers)                     │
│  • Validation                                        │
│  • Formatting                                        │
│  • Random generation                                 │
└─────────────────────────────────────────────────────┘
```

---

## 3. Module Design

### 3.1 Base Scheduler (Scheduler.h/cpp)

**Responsibility**: Abstract base class defining scheduler interface

**Key Methods:**
```cpp
virtual void schedule() = 0;           // Pure virtual - algorithm logic
int getTotalSeekMovement() const;      // Metric calculation
double getAverageSeekLength() const;   // Metric calculation
std::vector<int> getSeekSequence();    // Result access
```

**Design Pattern**: Template Method Pattern
- Base class defines workflow
- Derived classes implement specific algorithms
- Common metrics calculation centralized

**Why This Design?**
- Easy to add new algorithms (extend Scheduler)
- Code reuse (metrics calculation)
- Runtime polymorphism (algorithm selection)

---

### 3.2 Algorithm Implementations

#### FCFS (FCFS.h/cpp)
```cpp
void FCFS::schedule() {
    // Sequential processing
    for (request in requests) {
        seek_sequence.push(request);
    }
}
```

**Complexity**: O(n)  
**Memory**: O(n) for sequence storage  
**Algorithm**: Simple queue processing

#### SSTF (SSTF.h/cpp)
```cpp
void SSTF::schedule() {
    while (unserviced_requests) {
        closest = findClosest(current_position);
        seek_sequence.push(closest);
    }
}
```

**Complexity**: O(n²) - nested loops  
**Memory**: O(n) + O(n) boolean tracking  
**Algorithm**: Greedy nearest-neighbor selection

**Optimization Opportunity**: Could use priority queue → O(n log n)

#### SCAN (SCAN.h/cpp)
```cpp
void SCAN::schedule() {
    partition(requests, head_position);  // O(n)
    sort(left), sort(right);             // O(n log n)
    
    if (direction == "right") {
        service(right);
        reverse_and_service(left);
    }
}
```

**Complexity**: O(n log n) - sorting dominates  
**Memory**: O(n) for partitions  
**Algorithm**: Directional sweep with partitioning

#### C-SCAN (CSCAN.h/cpp)
```cpp
void CSCAN::schedule() {
    partition(requests, head_position);
    sort(left), sort(right);
    
    service(right);
    jump_to_start();  // Circular behavior
    service(left);
}
```

**Complexity**: O(n log n)  
**Memory**: O(n)  
**Algorithm**: Unidirectional sweep with wraparound

---

### 3.3 Utilities (Utils.h/cpp)

**Responsibility**: Helper functions for validation, formatting, metrics

**Key Functions:**
```cpp
bool isValidHeadPosition(int, int);
bool isValidDiskSize(int);
std::vector<int> generateRandomRequests(int, int);
void printHeader(string);
int calculateOptimizationScore(int, int, int);
```

**Design Decision**: Namespace instead of class
- No state needed
- Pure functions
- Easier to test
- Clear scope

---

## 4. Data Flow

### Single Algorithm Execution

```
User Input
    │
    ├─► Disk Requests: [98, 183, 37, 122, 14, 124, 65, 67]
    ├─► Head Position: 53
    ├─► Disk Size: 200
    └─► Algorithm: SSTF
    │
    ▼
Validation (Utils)
    │
    ▼
Algorithm Selection (main.cpp)
    │
    ▼
Scheduler Instantiation
    │
    └─► SSTF scheduler(requests, 53, 200)
    │
    ▼
Schedule Execution
    │
    └─► scheduler.schedule()
         │
         ├─► Find closest unserviced request
         ├─► Add to seek_sequence
         ├─► Mark as serviced
         └─► Repeat until all serviced
    │
    ▼
Metrics Calculation
    │
    ├─► calculateTotalSeekMovement()
    ├─► getAverageSeekLength()
    └─► calculateOptimizationScore()
    │
    ▼
Output Formatting
    │
    └─► Display results to terminal
```

---

## 5. Class Diagram

```
┌─────────────────────────────────┐
│          Scheduler              │ (Abstract Base)
├─────────────────────────────────┤
│ # requests: vector<int>         │
│ # head_position: int            │
│ # disk_size: int                │
│ # seek_sequence: vector<int>    │
│ # total_seek_movement: int      │
├─────────────────────────────────┤
│ + schedule(): void = 0          │ (Pure Virtual)
│ + getTotalSeekMovement(): int   │
│ + getAverageSeekLength(): double│
│ + getSeekSequence(): vector     │
└─────────────┬───────────────────┘
              │
      ┌───────┼───────┬───────┐
      │       │       │       │
      ▼       ▼       ▼       ▼
   ┌─────┐ ┌─────┐ ┌────┐ ┌──────┐
   │FCFS │ │SSTF │ │SCAN│ │CSCAN │
   └─────┘ └─────┘ └────┘ └──────┘
   
   Each implements: schedule()
```

---

## 6. Memory Layout

### Request Processing Example

**Input:**
```
Requests: [98, 183, 37, 122, 14, 124, 65, 67]
Head: 53
```

**SSTF Processing:**

```
Step 1: head=53, unserviced=[98,183,37,122,14,124,65,67]
        closest=65 (distance=12)
        sequence=[53,65]

Step 2: head=65, unserviced=[98,183,37,122,14,124,67]
        closest=67 (distance=2)
        sequence=[53,65,67]

Step 3: head=67, unserviced=[98,183,37,122,14,124]
        closest=98 (distance=31)
        sequence=[53,65,67,98]

... continue until all serviced
```

**Memory Usage:**
- `requests`: 8 integers = 32 bytes
- `seek_sequence`: ~9 integers = 36 bytes
- `serviced` (SSTF): 8 booleans = 8 bytes
- **Total**: ~76 bytes (trivial)

---

## 7. Algorithmic Comparison

| Algorithm | Time Complexity | Space Complexity | Seek Movement | Fairness |
|-----------|----------------|------------------|---------------|----------|
| FCFS      | O(n)           | O(n)             | Highest       | Fair     |
| SSTF      | O(n²)          | O(2n)            | Low           | Unfair   |
| SCAN      | O(n log n)     | O(n)             | Medium        | Fair     |
| C-SCAN    | O(n log n)     | O(n)             | Medium        | Fairest  |

---

## 8. Extension Points

### Adding New Algorithms

1. Create header: `include/LOOK.h`
2. Inherit from Scheduler
3. Implement `schedule()` method
4. Implement `algorithmName()` method
5. Add to main.cpp selection

**Example:**
```cpp
class LOOK : public Scheduler {
public:
    LOOK(const vector<int>&, int, int);
    void schedule() override;
protected:
    string algorithmName() const override;
};
```

### Adding New Metrics

1. Add calculation method to Scheduler base class
2. Update display in main.cpp
3. No algorithm changes needed (polymorphism)

---

## 9. Testing Strategy

### Unit Testing

```
Test Suite Structure:
├── test_fcfs.cpp
├── test_sstf.cpp
├── test_scan.cpp
├── test_cscan.cpp
└── test_utils.cpp
```

**Test Cases:**
- Empty request queue
- Single request
- Duplicate requests
- Boundary requests (0, disk_size-1)
- Invalid inputs

---

## 10. Performance Considerations

### Optimization Opportunities

**Current:**
- SSTF uses O(n²) nested loops

**Optimized:**
- Use priority queue (min-heap) → O(n log n)

**Trade-off:**
- Added complexity vs. marginal gain for small n
- Current implementation prioritizes readability (interview context)

### Benchmarking

Use `std::chrono::high_resolution_clock` for microsecond precision:

```cpp
auto start = chrono::high_resolution_clock::now();
scheduler.schedule();
auto end = chrono::high_resolution_clock::now();
auto duration = duration_cast<microseconds>(end - start);
```

---

## 11. Scalability Analysis

**Current Limits:**
- Request queue: ~10,000 requests (reasonable for simulation)
- Disk size: 10,000 cylinders (typical HDD)

**Bottlenecks:**
- SSTF O(n²) for large n
- Sorting in SCAN/C-SCAN dominates for large queues

**Real-World Considerations:**
- Actual disk schedulers run in kernel space
- Handle concurrent requests (not simulated here)
- Consider disk cache, rotational latency, transfer time

---

## 12. Design Trade-offs

### Simplicity vs. Realism

**Chosen**: Simplicity
- Pure seek time calculation
- No rotational latency
- No transfer time
- No disk cache simulation

**Rationale**:
- Educational focus
- Interview clarity
- Algorithm comparison focus

### Flexibility vs. Performance

**Chosen**: Flexibility
- Polymorphism for algorithm selection
- Virtual function overhead (minimal)
- Readable code over micro-optimizations

---

## 13. Comparison with Real Systems

### Linux Kernel Schedulers

Linux uses **mq-deadline**, **BFQ**, **none** (for SSDs)

**Our Implementation vs. Kernel:**

| Feature | Our Implementation | Linux Kernel |
|---------|-------------------|--------------|
| Execution | User space | Kernel space |
| Concurrency | Single-threaded | Multi-queue |
| Hardware | Simulated | Real devices |
| Metrics | Calculated | Measured |
| Purpose | Education | Production |

---

## 14. Future Architecture Enhancements

### Phase 2: Advanced Features

```
┌─────────────────────┐
│  ncurses TUI Layer  │ (Terminal UI)
└──────────┬──────────┘
           │
┌──────────▼──────────┐
│   Benchmark Engine  │ (Multi-run analysis)
└──────────┬──────────┘
           │
┌──────────▼──────────┐
│   Logging System    │ (Structured logs)
└─────────────────────┘
```

### Phase 3: Research Extensions

- Real disk trace replay (blktrace integration)
- SSD wear leveling simulation
- Multi-queue scheduling (NVMe)
- Machine learning-based scheduling

---

**Document Version:** 1.0  
**Last Updated:** 2025-06-09  
**Owner:** Storage I/O Scheduler Project
