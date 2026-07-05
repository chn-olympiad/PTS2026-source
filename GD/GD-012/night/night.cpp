#include <bits/stdc++.h>
using namespace std;

const int MXN = 255;
int N, M;
int av[MXN], bv[MXN];

void work() {
  cin >> N >> M;
  for (int i(0); i != N; ++i) cin >> av[i];
  for (int i(0); i != M; ++i) cin >> bv[i];
  if (M == 1) {
    int v(0);
    for (int i(0); i != N; ++i) 
      v ^= av[i];
    if (v == bv[0]) {
      cout << "Yes\n";
      for (int i(0); i != N - M; ++i) cout << "1 ";
      cout << '\n';
    } else {
      cout << "No\n";
    }
    return;
  }
  if (N > 16) {
    int v(0);
    for (int i(0); i != N; ++i) v ^= av[i];
    for (int i(0); i != M; ++i) v ^= bv[i];
    if (v) {
      cout << "No\n";
    } else {
      cout << "Yes\n";
      for (int i(0); i != N - M; ++i) cout << "1 ";
      cout << '\n';
    }
    return;
  }
  for (int s(0); s != (1 << (N - M)); ++s) {
    deque<int> que(av, av + N);
    for (int i(0); i != N - M; ++i) {
      if ((s >> i) & 1) {
        int x(que.back());
        que.pop_back();
        int y(que.back());
        que.pop_back();
        que.push_front(x ^ y);
      } else {
        int x(que.front());
        que.pop_front();
        int y(que.front());
        que.pop_front();
        que.push_back(x ^ y);
      }
    }
    if (que == deque<int>(bv, bv + M)) {
      cout << "Yes\n";
      for (int i(0); i != N - M; ++i)
        cout << ((s >> i) % 2 + 1) << ' ';
      cout << '\n';
      return;
    }
  }
  cout << "No\n";
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin.tie(nullptr)->sync_with_stdio(false);
  int dataid(0), T(0);
  for (cin >> dataid >> T; T--;) work();
  return 0;
}
