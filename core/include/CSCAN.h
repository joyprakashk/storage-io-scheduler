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
