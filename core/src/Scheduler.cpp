#include "../include/Scheduler.h"
#include <numeric>
#include <cmath>

Scheduler::Scheduler(const std::vector<int>& reqs, int head, int size)
    : requests(reqs), head_position(head), disk_size(size), total_seek_movement(0) {
}

int Scheduler::getTotalSeekMovement() const {
    return total_seek_movement;
}

double Scheduler::getAverageSeekLength() const {
    if (seek_sequence.size() <= 1) return 0.0;
    return static_cast<double>(total_seek_movement) / (seek_sequence.size() - 1);
}

std::vector<int> Scheduler::getSeekSequence() const {
    return seek_sequence;
}

std::string Scheduler::getAlgorithmName() const {
    return algorithmName();
}

void Scheduler::calculateTotalSeekMovement() {
    total_seek_movement = 0;
    for (size_t i = 1; i < seek_sequence.size(); i++) {
        total_seek_movement += std::abs(seek_sequence[i] - seek_sequence[i-1]);
    }
}
