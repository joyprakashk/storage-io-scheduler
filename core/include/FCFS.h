#ifndef FCFS_H
#define FCFS_H

#include "Scheduler.h"

// First-Come, First-Served Algorithm
// Processes requests in the order they arrive
// No optimization - baseline algorithm
class FCFS : public Scheduler {
public:
    FCFS(const std::vector<int>& reqs, int head, int size);
    void schedule() override;

protected:
    std::string algorithmName() const override;
};

#endif
