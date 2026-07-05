#include <bits/stdc++.h>
using namespace std;
int main() {
   ifstream cin("night.in");
   ofstream cout("night.out");
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   int c, t;
   cin >> c >> t;
   while (t--) {
      int n, m;
      cin >> n >> m;
      vector<int> a(n + 1), b(m + 1);
      for (int i = 1; i <= n; i++) cin >> a[i];
      for (int i = 1; i <= m; i++) cin >> b[i];
      if (c >= 1 && c <= 2) {
         for (int i = 0; i < 1 << n - m; i++) {
            deque<int> p, q;
            for (int j = 1; j <= n; j++) p.emplace_back(a[j]);
            for (int j = 1; j <= m; j++) q.emplace_back(b[j]);
            for (int j = 0; j < n - m; j++)
               if (i >> j & 1) {
                  int x = p.back(); p.pop_back();
                  int y = p.back(); p.pop_back();
                  p.emplace_front(x ^ y);
               }
               else {
                  int x = p.front(); p.pop_front();
                  int y = p.front(); p.pop_front();
                  p.emplace_back(x ^ y);
               }
            if (p == q) {
               cout << "Yes\n";
               for (int j = 0; j < n - m; j++) cout << (i >> j & 1) + 1 << " ";
               cout << "\n"; goto end;
            }
         }
         cout << "No\n"; end:;
      }
      if (c == 3) {
         int x = 0;
         for (int i = 1; i <= n; i++) x ^= a[i];
         if (x ^ b[1]) cout << "No\n";
         else {
            cout << "Yes\n";
            for (int i = 1; i < n; i++) cout << "1 ";
            cout << "\n";
         }
      }
   }
   return 0;
}