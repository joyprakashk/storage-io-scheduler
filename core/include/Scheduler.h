#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include <string>

// Base class for all disk scheduling algorithms
// Uses polymorphism to allow runtime algorithm selection
class Scheduler {
protected:
    std::vector<int> requests;      // Disk request queue
    int head_position;              // Initial head position
    int disk_size;                  // Total disk size (cylinders)
    std::vector<int> seek_sequence; // Order of disk accesses
    int total_seek_movement;        // Total head movement

public:
    Scheduler(const std::vector<int>& reqs, int head, int size);
    virtual ~Scheduler() = default;

    // Pure virtual function - must be implemented by derived classes
    virtual void schedule() = 0;

    // Common metrics calculation
    int getTotalSeekMovement() const;
    double getAverageSeekLength() const;
    std::vector<int> getSeekSequence() const;
    std::string getAlgorithmName() const;

protected:
    virtual std::string algorithmName() const = 0;
    void calculateTotalSeekMovement();
};

#endif
