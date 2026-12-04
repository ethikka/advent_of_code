#include <sstream>
#include "../common/lib.h"

bool match(std::string& subcode, std::string barcode)
{
    int const s = subcode.size();
    int i(0);
    for (auto a : barcode) {
        auto& b = subcode[i];
        if (b == '?') b = a;
        i = (i + 1) % s;
        if (a != '?' && a != b) return false;
    }
    return true;
}

int smallest_repeat(std::string const& barcode)
{
    for (int size = 1; size <= barcode.size(); ++size) 
        if (std::string subcode = barcode.substr(0, size); match(subcode, barcode)) 
            return subcode.size();
    return barcode.size();
}

std::pair<std::uintmax_t,std::uintmax_t> solve() {
  std::pair<std::uintmax_t,std::uintmax_t> res;
  std::string line, lline;

  while (std::getline(std::cin, line)) {
    lline += line;
    res.first += smallest_repeat(line);
  } 
  res.second = smallest_repeat(lline);
  return res;
}