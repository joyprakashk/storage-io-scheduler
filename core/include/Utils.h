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

#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <string>


namespace Utils {
    // Input validation
    bool isValidHeadPosition(int head, int disk_size);
    bool isValidDiskSize(int size);
    bool isValidRequest(int request, int disk_size);

    // Random workload generation
    std::vector<int> generateRandomRequests(int count, int disk_size);

    // Output formatting
    void printHeader(const std::string& title);
    void printSeparator(int length = 50);
    std::string getCurrentTimestamp();

    // Metrics calculation
    int calculateOptimizationScore(int total_seek, int num_requests, int disk_size);
}

#endif
