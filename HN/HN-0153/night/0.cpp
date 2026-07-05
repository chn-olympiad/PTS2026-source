#include <bits/stdc++.h>
using namespace std;
using LL = long long;
const int N = 255;
int c, t, n, m, a[N], b[N];
int main() {
  cin.tie(0)->sync_with_stdio(0);
  cin >> n;
  for (int i = 0; i < (1 << n - 2); i++) {
    deque<vector<int>> q;
    for (int j = 1; j <= n; j++) q.push_back({j});
    for (int j = 0; j < n - 2; j++) {
      if ((i >> j) & 1) {
        auto x = q.back();
        q.pop_back();
        for (int y : q.back()) x.push_back(y);
        q.pop_back(), q.push_front(x);
      } else {
        auto x = q.front();
        q.pop_front();
        for (int y : q.front()) x.push_back(y);
        q.pop_front(), q.push_back(x);
      }
    }
    sort(q.front().begin(), q.front().end());
    for (int x : q.front()) cout << x << " ";
    // cout << "\n";
    // sort(q.back().begin(), q.back().end());
    // for (int x : q.back()) cout << x << " ";
    cout << "\n\n";
  }
  return 0;
}
/*
3 4 5 6 

1 2 3 8 9 

1 2 3 8 9 

5 6 7 8 9 

8 9 

5 6 

5 6 

2 3 

8 9 

5 6 

5 6 

2 3 

5 6 

2 3 

1 2 3 9 

6 7 8 9 

5 6 7 8 9 

2 3 4 5 6 

1 2 3 4 5 6 9 

1 2 3 6 7 8 9 

1 2 3 4 5 6 9 

1 2 3 6 7 8 9 

1 2 3 6 7 8 9 

3 4 5 6 7 8 9 

1 2 3 4 5 6 9 

1 2 3 6 7 8 9 

1 2 3 6 7 8 9 

3 4 5 6 7 8 9 

6 7 8 9 

3 4 5 6 

3 4 5 6 

1 2 3 8 9 

5 6 

2 3 

1 2 3 9 

6 7 8 9 

9 

6

3 

8 9

3 4 5 6 

1 2 3 8 9

5 6 7 8 9 

8 9 

5 6 

5 6 

2 3 

1 2 3 4 5 6 9 

1 2 3 6 7 8 9 

1 2 3 6 7 8 9 

3 4 5 6 7 8 9 

6 7 8 9 

3 4 5 6 

3 4 5 6 

1 2 3 8 9 

3 4 5 6 7 8 9 

1 2 3 4 5 6 8 9 

1 2 3 4 5 6 8 9 

1 2 3 5 6 7 8 9 

1 2 3 4 5 6 8 9 

1 2 3 5 6 7 8 9 

1 2 3 5 6 7 8 9 

2 3 4 5 6 7 8 9 

3 4 5 6 7 8 9 

1 2 3 4 5 6 8 9 

1 2 3 5 6 7 8 9 

2 3 4 5 6 7 8 9 

5 6 7 8 9 

2 3 4 5 6 

1 2 3 4 5 6 9 

1 2 3 6 7 8 9 

3 4 5 6 

1 2 3 8 9 

1 2 3 8 9 

5 6 7 8 9 

8 9 

5 6 

2 3 

1 2 3 9 

6 7 8 9 

3 4 5 6 7 8 9 
*/