#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>
#include "perm.h"

using namespace std;
using LL = long long;
using PII = pair<int, int>;
constexpr int kN = 3e4 + 1;

void init(int Tc, int T) {}

bool vis[kN];
vector<int> perm(int n) {
  fill_n(vis, n, 0);
  vector<int> p(n, -1);
  vector<PII> que;
  int pos = n - 1;
  for (int lst = n; lst > 0; pos--) {
    int cur = (pos == 0 ? 0 : query(0, pos - 1));
    assert(cur <= lst);
    if (cur < lst)
      vis[p[pos] = cur] = 1;
    else
      que.emplace_back(cur, pos);
    lst = cur;
  }

  for (int lst = n, i = 0; i <= pos; i++) {
    int cur = query(i + 1, n - 1);
    assert(cur <= lst);
    if (cur < lst)
      vis[p[i] = cur] = 1;
    else
      que.emplace_back(cur, i);
    lst = cur;
  }
  vector<int> vec;
  for (int i = 0; i < n; i++)
    !vis[i] && (vec.push_back(i), 0);
  sort(que.begin(), que.end(), greater<PII>());
  assert(que.size() == vec.size());
  for (int i = 0; i < que.size(); i++)  {
    assert(vec.back() > que[i].first);
    p[que[i].second] = vec.back(), vec.pop_back();
  }
  return p;
}