#pragma once
#include <string>
#include "wmi.h"

std::string Resolution();
std::string RefreshRate();
int MonitorCount();
std::string GPUDriver(WMI& wmi);
