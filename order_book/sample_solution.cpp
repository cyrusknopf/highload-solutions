#include <cassert>
#include <iostream>
#include <map>

using namespace std;

#define NUM_ENTRIES 1000000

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
    int cost = 0;
    while (shares > 0) {
      auto it = orders.begin();
      int size = min(shares, it->second);
      shares -= size;
      cost += size * it->first;
      it->second -= size;
      if (it->second == 0)
        orders.erase(it);
    }
    return cost;
  }
  size_t size() const { return orders.size(); }
};

auto main() -> int {
  OrderBook orderbook;
  for (int i = 0; i < NUM_ENTRIES; i++) {
    char c;
    cin >> c;
    assert(c == '+' || c == '-' || c == '=');
    switch (c) {
    case '+':
      int size, price;
      cin >> price >> size;
      assert(price >= 0 && size >= 0);
      orderbook.add(price, size);
      break;

    case '-':
      int pos;
      cin >> pos;
      assert(pos >= 0);
      orderbook.remove(pos);
      break;

    case '=':
      cin >> size;
      assert(size >= 0);
      orderbook.buy(size);
      break;
    }
  }

  // buy 1000 shares and report the total cost
  cout << orderbook.buy(1000) << endl;

  // After the 1,000,000 operations the stream must be at EOF. Allow optional
  // trailing whitespace/newlines but reject any other trailing bytes.
  char extra;
  while (cin.get(extra)) {
    assert(extra == ' ' || extra == '\t' || extra == '\n' || extra == '\r');
  }
  return 0;
}
