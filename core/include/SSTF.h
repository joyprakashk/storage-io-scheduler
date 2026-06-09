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
