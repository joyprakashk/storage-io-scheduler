#ifndef SSTF_H
#define SSTF_H

#include "Scheduler.h"

// Shortest Seek Time First Algorithm
// Greedy approach: always service the closest request
// Minimizes seek time but can cause starvation
class SSTF : public Scheduler {
public:
    SSTF(const std::vector<int>& reqs, int head, int size);
    void schedule() override;

protected:
    std::string algorithmName() const override;

private:
    int findClosestRequest(int current, std::vector<bool>& serviced);
};

#endif
