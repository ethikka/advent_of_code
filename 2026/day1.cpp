#include <sstream>
#include <vector>
#include <algorithm>
#include <map>
#include "../common/lib.h"

std::pair<std::uintmax_t,std::uintmax_t> solve() {
  std::map<int,int> counts;
  std::vector<std::pair<int,int>> cv;

  int line;
  while (std::cin >> line) counts[line]++;
  for (auto& it : counts) cv.push_back(it); 
  std::sort(cv.begin(), cv.end(), [](std::pair<int, int>& a, std::pair<int, int>& b){ return a.second < b.second; });
  return { cv.at(cv.size()-1).first*cv.at(cv.size()-2).first*cv.at(cv.size()-3).first, cv.at(0).first*cv.at(1).first*cv.at(2).first };
}
