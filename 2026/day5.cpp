#include <sstream>
#include <functional>
#include <vector>
#include <algorithm>
#include <cmath>
#include <set>
#include <queue>
#include "../common/lib.h"

std::string toOctal(int value) {
    std::ostringstream out;
    out << std::oct << value;
    return out.str();
}

class fancymw {
  private:
    int64_t display = 0;
    std::vector<std::function<void()>> buttons;
    void append(int num) { display *= 10; display += num; }
    void mul(int num) { display *= num; }
    void div(int num) { display /= num; }
    void subst(char a, char b) { std::string tmpdisp = std::to_string(display);  std::replace( tmpdisp.begin(), tmpdisp.end(), a, b); display = std::stoll(tmpdisp); }
    void bksp() { display /= 10; }
    void oct() { display = std::stoll(toOctal(display)); }
  public:
    void addButton(std::string f) {
      switch (f[0]) {
        case 'b': buttons.push_back([this]() { bksp(); }); break;
        case 'o': buttons.push_back([this]() { oct(); }); break;
        case '/': buttons.push_back([this,f]() { div(f[1]-'0'); }); break;
        case '*': buttons.push_back([this,f]() { mul(f[1]-'0'); }); break;
        default:
          if (f.size() > 1) buttons.push_back([this,f]() { subst(f[0], f[3]); });
          else buttons.push_back([this,f]() { append(f[0]-'0'); });
      }
    };

    int64_t permuatations(int num) {
      int64_t res(0), p = std::pow(10, num);
      std::set<int64_t> seen;

      for (int n, i = 0; i < p; n = ++i) {
        display = 0;
        while(n > 0) {
          int b = n % 10;
          if (b > 0 && b <= buttons.size()) buttons[b-1]();
          n /= 10;
        }
        seen.insert(display);
      }
      for (const auto &val : seen) res += val;
      return res;
    };

    int64_t b() {
      std::set<int64_t> seen;
      display = 0;
      std::queue<int64_t> q;
      q.push(0);
      while (!q.empty()) {
        int n = q.front();
        q.pop();
        if (seen.count(n)) continue;
        seen.insert(n);
        for (size_t i = 0; i < buttons.size(); i++) {
          display = n;
          buttons[i]();
          if (display >= 10000) continue;
          q.push(display);
        }
      }
      int64_t res(0);
      for (const auto &val : seen) res += val;
      return res;
    }
};

std::pair<std::uintmax_t,std::uintmax_t> solve() {
  fancymw microwave;
  std::string line;
  while (std::cin >> line) microwave.addButton(line.substr(1, line.size()-2));

  return { microwave.permuatations(3), microwave.b() };
}
