#include "../include/CSCAN.h"
#include <algorithm>

CSCAN::CSCAN(const std::vector<int>& reqs, int head, int size, const std::string& dir)
    : Scheduler(reqs, head, size), direction(dir) {
}

void CSCAN::schedule() {
    seek_sequence.clear();
    seek_sequence.push_back(head_position);

    std::vector<int> left, right;

    // Partition requests
    for (int request : requests) {
        if (request < head_position) {
            left.push_back(request);
        } else {
            right.push_back(request);
        }
    }

    // Sort both partitions
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());

    if (direction == "right") {
        // Service right side
        for (int req : right) {
            seek_sequence.push_back(req);
        }
        // Go to disk end
        if (!right.empty() && right.back() != disk_size - 1) {
            seek_sequence.push_back(disk_size - 1);
        }
        // Jump to disk start
        if (!left.empty()) {
            seek_sequence.push_back(0);
            // Service left side
            for (int req : left) {
                seek_sequence.push_back(req);
            }
        }
    } else {
        // Service left side (reverse order)
        std::reverse(left.begin(), left.end());
        for (int req : left) {
            seek_sequence.push_back(req);
        }
        // Go to disk start
        if (!left.empty() && left.front() != 0) {
            seek_sequence.push_back(0);
        }
        // Jump to disk end
        if (!right.empty()) {
            seek_sequence.push_back(disk_size - 1);
            // Service right side (reverse order)
            std::reverse(right.begin(), right.end());
            for (int req : right) {
                seek_sequence.push_back(req);
            }
        }
    }

    calculateTotalSeekMovement();
}

std::string CSCAN::algorithmName() const {
    return "C-SCAN";
}
