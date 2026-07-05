// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static && ./starmap
#include "starmap.h"
#include <bits/stdc++.h>

const int kMaxN = 705;

void init(int c, int t) {
  static bool vis[kMaxN][2];
  int n = 100, k = 14, p = n * (n - 1) / 2;
  memset(vis, 0, sizeof(vis));
  for (int v = 0; v <= p; ++v) {
    for (int i = 0; i <= n; ++i) {
      for (int j = 0; j <= n - i; ++j) {
        for (int x = 0; x <= n - i - j; ++x) {
          int y = n - i - j - x;
          int sum = v * i + (v + 1) * j + (v + 2) * x + (v + 3) * y;
          if (sum % k != 0 || sum / k > p) continue;
          int c = sum / k;
          if (vis[std::min(i + x, j + y)][c % 2]) continue;
          bool fl = 1;
          for (int l = 0; l <= c; ++l) {
            int ss = i * std::min(l, v) + j * std::min(l, v + 1) + x * std::min(l, v + 2) + y * std::min(l, v + 3);
            if (ss > l * k) { fl = 0; break; }
          }
          if (fl) vis[std::min(i + x, j + y)][c % 2] = 1;
        }
      }
    }
  }
  for (int r = 0; r < 2; ++r) {
    for (int i = 0; i <= n; ++i) std::cerr << vis[std::min(i, n - i)][r] << ' ';
    std::cerr << '\n';
  }
  return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
  static bool vis[kMaxN][2];
  static std::vector<int> f[kMaxN][2];
  memset(vis, -1, sizeof(vis));
  if (n <= 18) {
    for (int v = 0; v <= p; ++v) {
      for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n - i; ++j) {
          for (int x = 0; x <= n - i - j; ++x) {
            int y = n - i - j - x;
            int sum = v * i + (v + 1) * j + (v + 2) * x + (v + 3) * y;
            if (sum % k != 0 || sum / k > p) continue;
            int c = sum / k;
            if (vis[std::min(i + x, j + y)][c % 2]) continue;
            bool fl = 1;
            for (int l = 0; l <= c; ++l) {
              int ss = i * std::min(l, v) + j * std::min(l, v + 1) + x * std::min(l, v + 2) + y * std::min(l, v + 3);
              if (ss > l * k) { fl = 0; break; }
            }
            if (fl) {
              std::vector<int> vec;
              for (int z = 1; z <= i; ++z) vec.emplace_back(v);
              for (int z = 1; z <= j; ++z) vec.emplace_back(v + 1);
              for (int z = 1; z <= x; ++z) vec.emplace_back(v + 2);
              for (int z = 1; z <= y; ++z) vec.emplace_back(v + 3);
              vis[std::min(i + x, j + y)][c % 2] = 1;
              vis[std::min(i + x, j + y)][c % 2] = 1;
            }
          }
        }
      }
    }
  }
}
