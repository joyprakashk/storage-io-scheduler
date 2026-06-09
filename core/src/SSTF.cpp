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

#include "../include/SSTF.h"

#include <cmath>
#include <limits>

SSTF::SSTF(const std::vector<int>& reqs, int head, int size)
    : Scheduler(reqs, head, size) {
}

void SSTF::schedule() {
    seek_sequence.clear();
    seek_sequence.push_back(head_position);

    std::vector<bool> serviced(requests.size(), false);
    int current_position = head_position;

    // Service all requests by always choosing closest
    for (size_t i = 0; i < requests.size(); i++) {
        int closest = findClosestRequest(current_position, serviced);
        if (closest != -1) {
            serviced[closest] = true;
            current_position = requests[closest];
            seek_sequence.push_back(current_position);
        }
    }

    calculateTotalSeekMovement();
}

int SSTF::findClosestRequest(int current, std::vector<bool>& serviced) {
    int min_distance = std::numeric_limits<int>::max();
    int closest_index = -1;

    for (size_t i = 0; i < requests.size(); i++) {
        if (!serviced[i]) {
            int distance = std::abs(requests[i] - current);
            if (distance < min_distance) {
                min_distance = distance;
                closest_index = i;
            }
        }
    }

    return closest_index;
}

std::string SSTF::algorithmName() const {
    return "SSTF";
}
