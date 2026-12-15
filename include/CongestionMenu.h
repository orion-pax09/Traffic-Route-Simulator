#ifndef CONGESTION_MENU_H
#define CONGESTION_MENU_H
#include "Congestion.h"
#include "Rerouting.h"
#include "Statistics.h"

// rerouting and stats may be nullptr; then their options are hidden
void runCongestionMenu(CongestionManager& cm, Rerouting* rerouting = nullptr,
                       StatisticsManager* stats = nullptr);

#endif