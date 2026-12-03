#include <sstream>
#include <map>
#include "../common/lib.h"
#include "../common/grid2d.h"

vector2<int> count_squares(tbb::grid2d<char>& g, vector2<int> v) {
    int count_a(0), count_b(0);
    for (auto e : g.find_elements('#')) {
      if (e.x < v.x) continue;
      if (e.x == v.x && e.y > v.y) {
        int offset = e.y-v.y;
        if (g.has_element(vector2<int>(v.x+offset, v.y)) && g.has_element(vector2<int>(v.x+offset, v.y+offset))) 
          count_a++;
      }

      if (e.x >= v.x && e != v && e.y > v.y) {
        vector2<int> offset = e-v;
        if (g.has_element(v+vector2<int>(-offset.y, offset.x)) && g.has_element(v+vector2<int>(-offset.y, offset.x)+offset))
          count_b++;
      }
    }
  return {count_a, count_b};
}

std::pair<std::uintmax_t, std::uintmax_t> solve() {
    std::pair<std::uintmax_t, std::uintmax_t> res;
    tbb::grid2d<char> g;
    std::map<int, std::set<int>> x_vals, y_vals;

    g.read('.');
    for (auto e : g.get_raw()) {
      auto r = count_squares(g, e.first);
      res.first += r.first;
      res.second += r.second;
    }
    return res;
}