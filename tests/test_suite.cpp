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

#include <iostream>
#include <cassert>
#include <vector>

#include "FCFS.h"
#include "SSTF.h"
#include "SCAN.h"
#include "CSCAN.h"
#include "Utils.h"

void test_fcfs_basic() {
    std::vector<int> requests = {98, 183, 37, 122, 14, 124, 65, 67};
    FCFS scheduler(requests, 53, 200);
    scheduler.schedule();
    
    auto sequence = scheduler.getSeekSequence();
    assert(sequence.size() == 9); // head + 8 requests
    assert(sequence[0] == 53);
    assert(sequence[1] == 98);
    
    std::cout << "✓ FCFS basic test passed\n";
}

void test_sstf_basic() {
    std::vector<int> requests = {98, 183, 37, 122, 14, 124, 65, 67};
    SSTF scheduler(requests, 53, 200);
    scheduler.schedule();
    
    auto sequence = scheduler.getSeekSequence();
    assert(sequence.size() == 9);
    assert(sequence[0] == 53);
    
    int total_seek = scheduler.getTotalSeekMovement();
    assert(total_seek > 0);
    
    std::cout << "✓ SSTF basic test passed\n";
}

void test_scan_basic() {
    std::vector<int> requests = {98, 183, 37, 122, 14, 124, 65, 67};
    SCAN scheduler(requests, 53, 200);
    scheduler.schedule();
    
    auto sequence = scheduler.getSeekSequence();
    assert(sequence.size() >= 9); // May include disk end
    assert(sequence[0] == 53);
    
    std::cout << "✓ SCAN basic test passed\n";
}

void test_cscan_basic() {
    std::vector<int> requests = {98, 183, 37, 122, 14, 124, 65, 67};
    CSCAN scheduler(requests, 53, 200);
    scheduler.schedule();
    
    auto sequence = scheduler.getSeekSequence();
    assert(sequence.size() >= 9);
    assert(sequence[0] == 53);
    
    std::cout << "✓ C-SCAN basic test passed\n";
}

void test_empty_requests() {
    std::vector<int> requests = {};
    FCFS scheduler(requests, 50, 200);
    scheduler.schedule();
    
    auto sequence = scheduler.getSeekSequence();
    assert(sequence.size() == 1); // Only head position
    assert(scheduler.getTotalSeekMovement() == 0);
    
    std::cout << "✓ Empty requests test passed\n";
}

void test_single_request() {
    std::vector<int> requests = {100};
    FCFS scheduler(requests, 50, 200);
    scheduler.schedule();
    
    auto sequence = scheduler.getSeekSequence();
    assert(sequence.size() == 2);
    assert(sequence[0] == 50);
    assert(sequence[1] == 100);
    assert(scheduler.getTotalSeekMovement() == 50);
    
    std::cout << "✓ Single request test passed\n";
}

void test_utils_validation() {
    assert(Utils::isValidHeadPosition(50, 200) == true);
    assert(Utils::isValidHeadPosition(-1, 200) == false);
    assert(Utils::isValidHeadPosition(200, 200) == false);
    
    assert(Utils::isValidDiskSize(200) == true);
    assert(Utils::isValidDiskSize(0) == false);
    assert(Utils::isValidDiskSize(-100) == false);
    
    std::cout << "✓ Utils validation test passed\n";
}

void test_random_generation() {
    auto requests = Utils::generateRandomRequests(10, 200);
    assert(requests.size() == 10);
    
    for (int req : requests) {
        assert(req >= 0 && req < 200);
    }
    
    std::cout << "✓ Random generation test passed\n";
}

int main() {
    std::cout << "\n================================\n";
    std::cout << "Running Test Suite\n";
    std::cout << "================================\n\n";
    
    test_fcfs_basic();
    test_sstf_basic();
    test_scan_basic();
    test_cscan_basic();
    test_empty_requests();
    test_single_request();
    test_utils_validation();
    test_random_generation();
    
    std::cout << "\n================================\n";
    std::cout << "All tests passed! ✓\n";
    std::cout << "================================\n\n";
    
    return 0;
}
