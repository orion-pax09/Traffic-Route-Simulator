
#include "BusiestJunction.h"
#include <iostream>
#include <algorithm>

using namespace std;

// ============================================
// PARTITION FUNCTION
// Highest average waiting time comes first
// ============================================

int BusiestJunctionManager::Partition(
    vector<JunctionWaitingStats>& statistics,
    int low,
    int high
) const {

    double pivot = statistics[high].averageWaitingTime;

    int i = low - 1;

    for (int j = low; j < high; j++) {

        if (statistics[j].averageWaitingTime > pivot ||
            (statistics[j].averageWaitingTime == pivot &&
             statistics[j].junctionID < statistics[high].junctionID)) {

            i++;

            swap(statistics[i], statistics[j]);
        }
    }

    swap(statistics[i + 1], statistics[high]);

    return i + 1;
}

// ============================================
// QUICK SORT
// ============================================

void BusiestJunctionManager::QuickSort(
    vector<JunctionWaitingStats>& statistics,
    int low,
    int high
) const {

    if (low < high) {

        int pivotIndex = Partition(statistics, low, high);

        QuickSort(statistics, low, pivotIndex - 1);

        QuickSort(statistics, pivotIndex + 1, high);
    }
}

// ============================================
// FEATURE 28: DISPLAY BUSIEST JUNCTIONS
// ============================================

void BusiestJunctionManager::DisplayBusiestJunctions(
    const WaitingTimeManager& waitingManager
) const {

    vector<JunctionWaitingStats> statistics =
        waitingManager.GetAllJunctionStatistics();

    cout << "\n========== BUSIEST JUNCTIONS ==========\n";

    if (statistics.empty()) {

        cout << "No Completed Waiting Records Available.\n";
        cout << "=======================================\n";

        return;
    }

    QuickSort(
        statistics,
        0,
        static_cast<int>(statistics.size()) - 1
    );

    cout << "Ranking is based on Average Waiting Time.\n\n";

    for (int i = 0; i < static_cast<int>(statistics.size()); i++) {

        cout << "Rank: " << i + 1 << endl;

        cout << "Junction ID: "
             << statistics[i].junctionID << endl;

        cout << "Vehicles Served: "
             << statistics[i].completedVehicles << endl;

        cout << "Total Waiting Time: "
             << statistics[i].totalWaitingTime
             << " seconds\n";

        cout << "Average Waiting Time: "
             << statistics[i].averageWaitingTime
             << " seconds\n";

        cout << "---------------------------------------\n";
    }

    cout << "=======================================\n";
}
