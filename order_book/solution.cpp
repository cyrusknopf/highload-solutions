#include <cassert>
#include <iostream>
#include <map>
#include <vector>

using namespace std;

static constexpr int n_updates = 1'000'000;

// struct level_t {
// int price_; // must be first member
using level_t = vector<int>;
// };

struct book_t {
  void add(int price, int sz);
  void remove(int pos);
  int buy(int quant);

  map<int, level_t> lvls_;
};

static string dump_book(const book_t &b) {
  string out;

  for (const auto &[p, l] : b.lvls_) {
    out += format(" [ {} ] -> ( {} ) \n", p, l);
  }

  return out;
}

inline void book_t::add(int price, int sz) { lvls_[price].emplace_back(sz); }

inline void book_t::remove(int pos) {
  for (auto &[p, l] : lvls_) {
    int sz = l.size();
    if (sz == 0)
      continue;

    if (pos >= sz) {
      pos -= sz;
      continue;
    }

    auto it = begin(l);
    advance(it, pos);
    assert(it != end(l));
    l.erase(it);
  }
}

inline int book_t::buy(int quant) {
  int cost = 0;
  int remaining = quant;

  auto fill_level = [&](int price, level_t &orders) {
    auto it = begin(orders);
    while (it != end(orders)) {
      int q = *it;
      int bought = min(remaining, q);
      cost += bought * price;
      remaining -= bought;
      if (bought == q)
        it++;
      if (remaining == 0)
        break;
    }
    orders.erase(begin(orders), it);
  };

  for (auto &[price, level] : lvls_) {
    fill_level(price, level);
    if (remaining == 0)
      break;
  }

  return cost;
}

auto main() -> int {
  book_t book;

  for (int i = 0; i < n_updates; i++) {
    // dump_book(book);
    char c;
    cin >> c;
    int x;
    cin >> x;
    assert(c == '+' || c == '-' || c == '=');
    if (c == '-')
      book.remove(x);
    else if (c == '=')
      book.buy(x);
    else if (c == '+') {
      int y;
      cin >> y;
      book.add(x, y);
    } else
      __builtin_unreachable();
  }

  cout << book.buy(1000) << '\n';
}
