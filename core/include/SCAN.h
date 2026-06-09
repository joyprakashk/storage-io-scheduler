#ifndef SCAN_H
#define SCAN_H

#include "Scheduler.h"

// SCAN Algorithm (Elevator Algorithm)
// Head moves in one direction servicing requests
// Reverses at disk end and continues
// Prevents starvation unlike SSTF
class SCAN : public Scheduler {
private:
    std::string direction; // "left" or "right"

public:
    SCAN(const std::vector<int>& reqs, int head, int size, const std::string& dir = "right");
    void schedule() override;

protected:
    std::string algorithmName() const override;
};

#endif
