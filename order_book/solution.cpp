#include <array>
#include <cassert>
#include <iostream>
#include <print>
#include <unordered_map>
#include <vector>

using namespace std;

static constexpr int n_updates = 1'000'000;

static constexpr int price_max = 5'000;

struct order_t {
  int sz_;
};

using orders_t = vector<order_t>;

using oid_idx_t = unordered_map<int , order_t*>;

struct book_t {
  void add(int price, int sz);
  void remove(int pos);
  int buy(int quant);

  array<orders_t, price_max> lvls_;

  int cur_oid_ = 0;
};

inline void book_t::add(int price, int sz) {
  assert(price < price_max);

  lvls_[price].push_back({sz});
}

inline void book_t::remove(int pos) {
  for (orders_t& os : lvls_) {
    if (os.empty()) {
      continue;
    }

    if (pos >= os.size()) {
      pos-=os.size();
      continue;
    }

    if (os.size() > pos) {
      auto it = begin(os) + pos;
      os.erase(it);
      break;
    }
  }
}

inline int book_t::buy(int quant) {
  int cost =  0;

  for (int p = 0; p < lvls_.size(); p++) {
    orders_t& os = lvls_[p];
    if (os.empty()) continue;

    auto it = begin(os);
    for (; it != end(os);) {
      int bought = min(quant, it->sz_);
      cost += bought * p;
      quant -= bought;
      it->sz_ -= bought;
      if (it->sz_ == 0) it = os.erase(it);
      if (quant == 0) break;
    }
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
