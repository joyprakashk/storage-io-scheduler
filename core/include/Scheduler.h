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

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include <string>


// Base class for all disk scheduling algorithms
// Uses polymorphism to allow runtime algorithm selection
class Scheduler {
protected:
    std::vector<int> requests;      // Disk request queue
    int head_position;              // Initial head position
    int disk_size;                  // Total disk size (cylinders)
    std::vector<int> seek_sequence; // Order of disk accesses
    int total_seek_movement;        // Total head movement

public:
    Scheduler(const std::vector<int>& reqs, int head, int size);
    virtual ~Scheduler() = default;

    // Pure virtual function - must be implemented by derived classes
    virtual void schedule() = 0;

    // Common metrics calculation
    int getTotalSeekMovement() const;
    double getAverageSeekLength() const;
    std::vector<int> getSeekSequence() const;
    std::string getAlgorithmName() const;

protected:
    virtual std::string algorithmName() const = 0;
    void calculateTotalSeekMovement();
};

#endif
