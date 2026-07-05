#include <iostream>
#include <queue>
using namespace std;
const int maxn = 255;
int C, T;
int a[maxn], b[maxn];
int n, m;
deque <int> q;
bool Check (int v) {
  while (q.size ()) q.pop_front ();
  for (int i = 1; i <= n; i++) q.push_back (a[i]);
  for (int i = 0; i < n - m; i++) {
    if (v & (1 << i)) {
      int x = q.front (); q.pop_front ();
      int y = q.front (); q.pop_front ();
      q.push_back (x ^ y);
    } else {
      int x = q.back (); q.pop_back ();
      int y = q.back (); q.pop_back ();
      q.push_front (x ^ y);
    }
  }
  for (int i = 1; i <= m; i++) {
    if (b[i] != q.front ()) return false;
    q.pop_front ();
  }
  return true;
}
int main () {
  freopen ("night.in", "r", stdin);
  freopen ("night.out", "w", stdout);
  cin.tie (0)->sync_with_stdio (false);
  cin >> C >> T;
  while (T--) {
    cin >> n >> m;
    int sum = 0;
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
      sum ^= a[i];
    }
    for (int i = 1; i <= m; i++) {
      cin >> b[i];
    }
    if (m == 1) {
      if (sum == b[1]) {
        cout << "Yes\n";
        for (int i = 1; i < n; i++) cout << 1 << ' ';
        cout << '\n';
      } else cout << "No\n";
      continue;
    }


    int ans = -1;
    for (int v = 0; v < (1 << n - m);  v++) {
      if (Check (v)) ans = v;
    }
    if (ans != -1) {
      cout << "Yes\n";
      if (n > m) {
        for (int i = 0; i < n - m; i++) {
          if (ans & (1 << i)) cout << 1 << ' ';
          else cout << 2 << ' ' ;
        }
      } 
      cout << '\n';
    } else cout << "No\n";
  }
  return 0;
}