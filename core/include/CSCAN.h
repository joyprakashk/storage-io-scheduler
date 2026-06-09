#ifndef CSCAN_H
#define CSCAN_H

#include "Scheduler.h"

// C-SCAN Algorithm (Circular SCAN)
// Head moves in one direction only
// Jumps back to start without servicing
// Provides more uniform wait times
class CSCAN : public Scheduler {
private:
    std::string direction; // "left" or "right"

public:
    CSCAN(const std::vector<int>& reqs, int head, int size, const std::string& dir = "right");
    void schedule() override;

protected:
    std::string algorithmName() const override;
};

#endif
