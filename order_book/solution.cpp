#include <cassert>
#include <iostream>
#include <map>
#include <vector>
#include <print>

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
  string out = "{\n";

  for (const auto &[p, l] : b.lvls_) {
    auto lvl = format("\t[ {} ] -> ( {} ) \n", p, l);
    out += lvl;
  }
  out += "};";

  return out;
}

inline void book_t::add(int price, int sz) {
  // println("add {} @ {}", sz, price);
  lvls_[price].emplace_back(sz);
}

inline void book_t::remove(int pos) {
  // println("remove @ {}", pos);
  for (auto it = begin(lvls_); it != end(lvls_); it++) {
    auto &[p, l] = *it;

    int sz = l.size();
    if (sz == 0)
      continue;

    if (pos >= sz) {
      pos -= sz;
      continue;
    }

    auto vit = begin(l);
    auto lvl_sz = l.size();
    advance(vit, pos);
    assert(vit != end(l));
    l.erase(vit);
    if (lvl_sz == 1) {
      lvls_.erase(it);
    }
    break;
  }
}

inline int book_t::buy(int quant) {
  // println("buy {}", quant);
  int cost = 0;
  int remaining = quant;

  auto fill_level = [&](int price, level_t &orders) {
    auto it = begin(orders);
    while (it != end(orders)) {
      int& q = *it;
      int bought = min(remaining, q);
      cost += bought * price;
      remaining -= bought;
      q -= bought;
      if (bought == q)
        it++;
      if (remaining == 0)
        break;
    }
    orders.erase(begin(orders), it);
  };

  auto it = begin(lvls_);
  for (; it != end(lvls_);) {
    auto& [price, level] = *it;
    fill_level(price, level);
    if (level.empty()) {
      it = lvls_.erase(it);
    } else {
      it++;
    }
    if (remaining == 0)
      break;
  }

  return cost;
}

auto main() -> int {
  book_t book;

  for (int i = 0; i < n_updates; i++) {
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

    // println("{}",dump_book(book));
  }

  cout << book.buy(1000) << '\n';
}
