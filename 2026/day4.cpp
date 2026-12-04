#include <sstream>
#include "../common/lib.h"

bool match(std::string& subcode, std::string& barcode)
{
    int s = subcode.size(), i(0);
    for (char a : barcode) {
        char& b = subcode[(i++)%s];
        if (b == '?') b = a;
        if (a != '?' && a != b) return false;
    }
    return true;
}

int smallest_repeat(std::string& barcode)
{
    for (int size = 1; size <= barcode.size(); ++size) 
        if (std::string subcode = barcode.substr(0, size); match(subcode, barcode)) 
            return subcode.size();
    return barcode.size();
}

std::pair<std::uintmax_t,std::uintmax_t> solve() {
  std::uintmax_t res(0);
  std::string line, longline;

  while (std::getline(std::cin, line)) {
    longline += line;
    res += smallest_repeat(line);
  } 
  return { res, smallest_repeat(longline) };
}