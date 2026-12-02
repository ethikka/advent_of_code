#include <sstream>
#include <map>
#include "../common/lib.h"

std::pair<std::uintmax_t,std::uintmax_t> solve() {
  std::map<char,int> counts;

  std::string waypointstring = "roygbv";
  int64_t f(0), f2(0), idx(0);
  char c;
  while (std::cin >> c) {
    int newidx = waypointstring.find(c);
    counts[c]++;
    f += (newidx <= idx ? 6-idx+newidx : newidx-idx);
    idx = newidx;
  }

  for(int i = 6, lastidx = 6; i > 0; i--, idx = (6+i)%6)
    if (counts[waypointstring[idx]] > 0) {
      f2 += (counts[waypointstring[idx]]*6) - (lastidx-idx);
      lastidx = idx;
    }

  return { f, f2 };
}
