#include "../include/Utils.h"
#include <iostream>
#include <iomanip>
#include <random>
#include <ctime>
#include <sstream>

namespace Utils {

bool isValidHeadPosition(int head, int disk_size) {
    return head >= 0 && head < disk_size;
}

bool isValidDiskSize(int size) {
    return size > 0 && size <= 10000;
}

bool isValidRequest(int request, int disk_size) {
    return request >= 0 && request < disk_size;
}

std::vector<int> generateRandomRequests(int count, int disk_size) {
    std::vector<int> requests;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, disk_size - 1);

    for (int i = 0; i < count; i++) {
        requests.push_back(dis(gen));
    }

    return requests;
}

void printHeader(const std::string& title) {
    printSeparator(50);
    std::cout << title << std::endl;
    printSeparator(50);
}

void printSeparator(int length) {
    std::cout << std::string(length, '=') << std::endl;
}

std::string getCurrentTimestamp() {
    time_t now = time(0);
    struct tm* tstruct = localtime(&now);
    char buf[80];
    
    strftime(buf, sizeof(buf), "%Y-%m-%d_%H-%M-%S", tstruct);
    return buf;
}

int calculateOptimizationScore(int total_seek, int num_requests, int disk_size) {
    if (num_requests == 0) return 0;

    // Theoretical worst case: traverse entire disk for each request
    int worst_case = disk_size * num_requests;
    
    // Theoretical best case: sequential access
    int best_case = disk_size / num_requests;

    // Calculate score (0-100)
    if (total_seek >= worst_case) return 0;
    
    double normalized = 1.0 - (static_cast<double>(total_seek - best_case) / (worst_case - best_case));
    int score = static_cast<int>(normalized * 100);
    
    return (score < 0) ? 0 : (score > 100 ? 100 : score);
}

}
