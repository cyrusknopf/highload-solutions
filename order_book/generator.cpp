#include <cassert>
#include <cstdint>
#include <ctime>
#include <iostream>
#include <map>
#include <string>
#include <print>

using namespace std;

static constexpr uint32_t n_updates = 1'000'000;

class OrderBook {
  multimap<int, int> orders;

public:
  void add(int price, int size) { orders.emplace(price, size); }

  void remove(int pos) {
    auto it = orders.begin();
    advance(it, pos);
    orders.erase(it);
  }

  int buy(int shares) {
    assert(total_vol() >= shares);
    int cost = 0;
    while (shares > 0) {
      auto it = orders.begin();
      int size = min(shares, it->second);
      shares -= size;
      cost += size * it->first;
      it->second -= size;
      if (it->second == 0) {
        orders.erase(it);
      }
    }
    return cost;
  }

  int total_vol() {
    int out = 0;
    for (auto &[_, sz] : orders) {
      out += sz;
    }
    return out;
  }

  size_t size() const { return orders.size(); }
};

static OrderBook book_;

static auto mkdel(int lvl) -> string { return "- " + to_string(lvl); }
static auto mkbuy(int amt) -> string { return "= " + to_string(amt); }
static auto mkput(int p, int s) -> string {
  return "+ " + to_string(p) + " " + to_string(s);
}

static auto generate_sell() -> string {
  int price = (rand() % 1999) + 1;
  int size = (rand() % 399) + 1;
  if (book_.total_vol() < 1000) {
    size += 1000;
  }
  book_.add(price, size);
  return mkput(price, size);
}

static auto generate_delete() -> string {
  int lvl = rand() % book_.size();
  book_.remove(lvl);
  return mkdel(lvl);
}

static auto generate_buy() -> string {
  int amnt = min(200, (rand() % book_.total_vol()) + 1);
  book_.buy(amnt);
  return mkbuy(amnt);
}

static auto generate_update() -> string {
  if (book_.total_vol() == 0) {
    return generate_sell();
  }

  int type = rand() % 3;
  switch (type) {
  case 0:
    return generate_sell();
  case 1:
    return generate_delete();
  case 2:
    return generate_buy();

  default:
    __builtin_unreachable();
  }
}

auto main(int argc, char** argv) -> int {
  assert(argc == 1 or argc == 2);
  int seed = time(nullptr);
  if (argc == 2) {
    seed = stoi(argv[1]);
  }
  
  srand(seed);

  for (uint32_t update = 0; update < n_updates - 1; update++) {
    cout << generate_update() << '\n';
    // generate_update();
  }
  {
    int p = rand() % 2000;
    int s = 1000;
    cout << mkput(p, s) << '\n';
    book_.add(p, s);
  }
  cerr << book_.buy(1000) << '\n';

  return 0;
}
