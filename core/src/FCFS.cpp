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
