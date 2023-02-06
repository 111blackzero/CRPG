#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>

//parse and load csv
std::vector<std::vector<std::string>> loadCSV(std::string fname);

void dumpCSV(std::vector<std::vector<std::string>> content);