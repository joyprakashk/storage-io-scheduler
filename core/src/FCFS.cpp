#include "../include/FCFS.h"

FCFS::FCFS(const std::vector<int>& reqs, int head, int size)
    : Scheduler(reqs, head, size) {
}

void FCFS::schedule() {
    seek_sequence.clear();
    seek_sequence.push_back(head_position);

    // Service requests in arrival order
    for (int request : requests) {
        seek_sequence.push_back(request);
    }

    calculateTotalSeekMovement();
}

std::string FCFS::algorithmName() const {
    return "FCFS";
}
