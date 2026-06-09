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
