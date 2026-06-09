// Storage I/O Scheduler - Linux-native storage scheduling simulator and benchmarking utility.
// Copyright (C) 2025-2027 Joyprakash Kalita
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License along
// with this program; if not, write to the Free Software Foundation, Inc.,
// 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
//

#include "../include/SCAN.h"

#include <algorithm>

SCAN::SCAN(const std::vector<int>& reqs, int head, int size, const std::string& dir)
    : Scheduler(reqs, head, size), direction(dir) {
}

void SCAN::schedule() {
    seek_sequence.clear();
    seek_sequence.push_back(head_position);

    std::vector<int> left, right;

    // Partition requests based on head position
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
        // Service right side first
        for (int req : right) {
            seek_sequence.push_back(req);
        }
        // Move to disk end if there were requests
        if (!right.empty() && right.back() != disk_size - 1) {
            seek_sequence.push_back(disk_size - 1);
        }
        // Reverse and service left side
        std::reverse(left.begin(), left.end());
        for (int req : left) {
            seek_sequence.push_back(req);
        }
    } else {
        // Service left side first
        std::reverse(left.begin(), left.end());
        for (int req : left) {
            seek_sequence.push_back(req);
        }
        // Move to disk start if there were requests
        if (!left.empty() && left.front() != 0) {
            seek_sequence.push_back(0);
        }
        // Service right side
        for (int req : right) {
            seek_sequence.push_back(req);
        }
    }

    calculateTotalSeekMovement();
}

std::string SCAN::algorithmName() const {
    return "SCAN";
}
