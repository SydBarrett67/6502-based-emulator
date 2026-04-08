#pragma once

#include <vector>
#include <string>
#include <cstdint>

std::vector<uint8_t> loadFromFile(const std::string& path);

void setRawMode();
void restoreMode();
