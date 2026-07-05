#include <bits/stdc++.h>
using namespace std;
int main() {
   ifstream cin("string.in");
   ofstream cout("string.out");
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   int c, t;
   cin >> c >> t;
   while (t--) {
      int n, k; string s;
      cin >> n >> k >> s;
      if (c >= 1 && c <= 3) {
         for (int i = 1; i <= 15; i++) {
            for (int j = 0; j < 1 << i; j++) {
               string t;
               for (int k = 0; k < i; k++) t += j >> k & 1 ^ 48;
               int cnt = 0, flag = 0;
               for (int l = 0; l < i; l++)
                  for (int r = l; r < i; r++)
                     if (t.substr(l, r - l + 1) < s) cnt++;
                     else if (t.substr(l, r - l + 1) == s) flag = 1;
               if (cnt == k && flag) {
                  cout << t << "\n";
                  goto end;
               }
            }
         }
         cout << "Impossible\n"; end:;
      }
      if (c >= 4 && c <= 6) {
         k -= n * (n + 1) / 2 - 1;
         if (k < 0) {
            cout << "Impossible\n";
            continue;
         }
         vector<int> f(k + 1, 1e9), pre(k + 1, -1);
         f[0] = 0;
         for (int i = 1; i <= k; i++) {
            for (int j = 1; j * (j + 1) / 2 <= i && j < n; j++)
               if (f[i] >= f[i - j * (j + 1) / 2] + j + 1)
                  f[i] = f[i - j * (j + 1) / 2] + j + 1, pre[i] = j;
            if (i >= n - 1 && f[i] >= f[i - n + 1] + 1) f[i] = f[i - n + 1] + 1, pre[i] = 0;
         }
         while (k)
            if (!pre[k]) s += "0", k -= n - 1;
            else {
               s += "1";
               for (int i = 1; i <= pre[k]; i++) s += "0";
               k -= pre[k] * (pre[k] + 1) / 2;
            }
         cout << s << "\n";
      }
      if (c >= 7 && c <= 9) {
         if (k < n * (n + 1) / 2 - 1) {
            cout << "Impossible\n";
            continue;
         }
         int x = 1;
         while (x * (x + 1) / 2 <= k) x++;
         int a = -1, b = -1;
         for (int i = 0; i <= x - n; i++)
            for (int j = 0; j <= i; j++)
               if (x * (x + 1) / 2 - (2 * i - j + 2) * (j + 1) / 2 == k)
                  a = i, b = j;
         if (!~a && !~b) {
            cout << "Impossible\n";
            continue;
         }
         for (int i = 1; i <= b; i++) s += "1";
         for (int i = 1; i <= a - b; i++) s += "0";
         for (int i = 1; i <= x - n - a; i++) cout << "0";
         cout << s << "\n";
      }
   }
   return 0;
}