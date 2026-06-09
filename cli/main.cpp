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
#include <iomanip>
#include <memory>
#include <chrono>
#include "FCFS.h"
#include "SSTF.h"
#include "SCAN.h"
#include "CSCAN.h"
#include "Utils.h"

void displayResults(Scheduler* scheduler) {
    auto start = std::chrono::high_resolution_clock::now();
    scheduler->schedule();
    auto end = std::chrono::high_resolution_clock::now();
    
    std::chrono::duration<double, std::micro> duration = end - start;

    Utils::printHeader("Storage I/O Scheduler Benchmark");
    
    std::cout << "\nAlgorithm: " << scheduler->getAlgorithmName() << "\n\n";
    
    std::cout << "Seek Sequence:\n";
    auto sequence = scheduler->getSeekSequence();
    for (size_t i = 0; i < sequence.size(); i++) {
        std::cout << sequence[i];
        if (i < sequence.size() - 1) std::cout << " -> ";
    }
    std::cout << "\n\n";

    int total_seek = scheduler->getTotalSeekMovement();
    double avg_seek = scheduler->getAverageSeekLength();
    
    std::cout << std::left;
    std::cout << std::setw(25) << "Total Seek Movement" << ": " << total_seek << "\n";
    std::cout << std::setw(25) << "Average Seek Length" << ": " << std::fixed << std::setprecision(2) << avg_seek << "\n";
    
    int score = Utils::calculateOptimizationScore(total_seek, sequence.size() - 1, 200);
    std::cout << std::setw(25) << "Optimization Score" << ": " << score << "/100\n";
    std::cout << std::setw(25) << "Execution Time" << ": " << std::fixed << std::setprecision(5) << duration.count() << " us\n\n";
    
    Utils::printSeparator(50);
}

void runSingleAlgorithm() {
    std::vector<int> requests;
    int head, disk_size;
    std::string algo_choice;

    std::cout << "Enter disk requests (space-separated, end with newline):\n";
    int req;
    while (std::cin >> req) {
        requests.push_back(req);
        if (std::cin.peek() == '\n') break;
    }

    std::cout << "Enter initial head position: ";
    std::cin >> head;

    std::cout << "Enter disk size: ";
    std::cin >> disk_size;

    std::cout << "Select algorithm (FCFS/SSTF/SCAN/CSCAN): ";
    std::cin >> algo_choice;

    std::cout << "\n";

    std::unique_ptr<Scheduler> scheduler;

    if (algo_choice == "FCFS") {
        scheduler = std::make_unique<FCFS>(requests, head, disk_size);
    } else if (algo_choice == "SSTF") {
        scheduler = std::make_unique<SSTF>(requests, head, disk_size);
    } else if (algo_choice == "SCAN") {
        scheduler = std::make_unique<SCAN>(requests, head, disk_size);
    } else if (algo_choice == "CSCAN") {
        scheduler = std::make_unique<CSCAN>(requests, head, disk_size);
    } else {
        std::cout << "Invalid algorithm choice.\n";
        return;
    }

    displayResults(scheduler.get());
}

void runComparison() {
    std::vector<int> requests;
    int head, disk_size;

    std::cout << "Enter disk requests (space-separated, end with newline):\n";
    int req;
    while (std::cin >> req) {
        requests.push_back(req);
        if (std::cin.peek() == '\n') break;
    }

    std::cout << "Enter initial head position: ";
    std::cin >> head;

    std::cout << "Enter disk size: ";
    std::cin >> disk_size;

    std::cout << "\n";

    // Run all algorithms
    std::unique_ptr<Scheduler> fcfs = std::make_unique<FCFS>(requests, head, disk_size);
    std::unique_ptr<Scheduler> sstf = std::make_unique<SSTF>(requests, head, disk_size);
    std::unique_ptr<Scheduler> scan = std::make_unique<SCAN>(requests, head, disk_size);
    std::unique_ptr<Scheduler> cscan = std::make_unique<CSCAN>(requests, head, disk_size);

    displayResults(fcfs.get());
    std::cout << "\n";
    displayResults(sstf.get());
    std::cout << "\n";
    displayResults(scan.get());
    std::cout << "\n";
    displayResults(cscan.get());
}

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    std::cout << "\n";
    Utils::printHeader("Storage I/O Scheduler");
    std::cout << "\nOptions:\n";
    std::cout << "  1. Run single algorithm\n";
    std::cout << "  2. Compare all algorithms\n";
    std::cout << "\nChoice: ";

    int choice;
    std::cin >> choice;

    std::cout << "\n";

    if (choice == 1) {
        runSingleAlgorithm();
    } else if (choice == 2) {
        runComparison();
    } else {
        std::cout << "Invalid choice.\n";
    }

    return 0;
}

