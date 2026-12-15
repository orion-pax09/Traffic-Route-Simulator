
#ifndef BUSIEST_JUNCTION_H
#define BUSIEST_JUNCTION_H

#include "WaitingTime.h"
#include <vector>

class BusiestJunctionManager {
private:
    void QuickSort(
        std::vector<JunctionWaitingStats>& statistics,
        int low,
        int high
    ) const;

    int Partition(
        std::vector<JunctionWaitingStats>& statistics,
        int low,
        int high
    ) const;

public:
    // FEATURE 28: Busiest Junction using Quick Sort
    void DisplayBusiestJunctions(
        const WaitingTimeManager& waitingManager
    ) const;
};

#endif
