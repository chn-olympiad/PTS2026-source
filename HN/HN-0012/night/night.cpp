#include <bits/stdc++.h>
using namespace std;

const int kN = 255;
int n, m;
int a[kN], b[kN];

namespace SubTask1 {

vector<int> path;

bool DFS(deque<int> a, const deque<int> &b) {
  if((a.size() == b.size()) && (a == b)) return 1;
  if(a.size() <= b.size()) return 0;
  auto ta = a;
  path.push_back(1);
  a.push_back(a[0] ^ a[1]);
  a.pop_front();
  a.pop_front();
  if(DFS(a, b)) return 1;
  path.back() = 2;
  a = ta;
  a.push_front(a.end() [-2] ^ a.end() [-1]);
  a.pop_back();
  a.pop_back();
  if(DFS(a, b)) return 1;
  path.pop_back();
  return 0;
}

void Solve() {
  cin >> n >> m;
  for(int i = 1; i <= n; i++) cin >> a[i];
  for(int i = 1; i <= m; i++) cin >> b[i];
  if(m == 1) {
    int sum = 0;
    for(int i = 1; i <= n; i++) sum ^= a[i];
    if(sum != b[1]) return void(cout << "No\n");
    cout << "Yes\n";
    for(int i = 1; i < n; i++) cout << 1 << " ";
    cout << "\n";
    return ;
  }
  deque<int> s (a + 1, a + n + 1);
  deque<int> t (b + 1, b + m + 1);
  path.clear();
  bool get = DFS(s, t);
  if(!get) cout << "No\n";
  else {
    cout << "Yes\n";
    for(int i : path) cout << i << " ";
    cout << "\n";
  }
}

}

namespace SubTask2 {

int pre[kN];
int bel[kN];

void Solve() {
  cin >> n >> m;
  for(int i = 1; i <= n; i++) cin >> a[i];
  for(int i = 1; i <= m; i++) cin >> b[i];
  if(m == 1) {
    int sum = 0;
    for(int i = 1; i <= n; i++) sum ^= a[i];
    if(sum != b[1]) return void(cout << "No\n");
    cout << "Yes\n";
    for(int i = 1; i < n; i++) cout << 1 << " ";
    cout << "\n";
    return ;
  }
  for(int i = 1; i <= n; i++) pre[i] = pre[i - 1] ^ a[i];
  for(int l = 0; l <= n; l++) {
    for(int r = l + 2; r <= n + 1; r++) {
      if(!l && (r > n)) continue;
      int lenl = l;
      int lenr = n - r + 1;
      if((lenl % 3 == lenr % 3) || !((n - lenl - lenr) % 3)) continue;
      int s2 = pre[r - 1] ^ pre[l];
      int s1 = pre[n] ^ s2;
      if((lenl + 1) % 3 == lenr % 3) swap(s1, s2);
      if((n - lenl - lenr) % 3 == 2) swap(s1, s2);
      if((s1 != b[1]) || (s2 != b[2])) continue;
      for(int i = 1; i <= n; i++) {
        if((i <= l) || (i >= r)) bel[i] = 1;
        else bel[i] = 2;
      }
      cout << "Yes\n";
      deque<int> q;
      for(int i = 1; i <= n; i++) q.push_back(i);
      while(q.size() > 2) {
        if(bel[q[0]] == bel[q[1]]) {
          cout << 1 << " ";
          q.push_back(q[0]);
          q.pop_front();
          q.pop_front();
        } else {
          cout << 2 << " ";
          q.push_front(q.back());
          q.pop_back();
          q.pop_back();
        }
      }
      cout << "\n";
      return ;
    }
  }
  cout << "No\n";
}

}

namespace SubTask3 {

bool f[kN][kN];
int lst[kN][kN];
int pre[kN];

void Solve() {
  // cin >> n >> m;
  // for(int i = 1; i <= n; i++) cin >> a[i];
  // for(int i = 1; i <= m; i++) cin >> b[i];
  // for(int i = 1; i <= n; i++) pre[i] = pre[i - 1] ^ a[i];
  // int sumb = 0;
  // for(int i = 1; i <= m; i++) sumb ^= b[i];
  // if(sumb != pre[n]) {
  //   cout << "No\n";
  //   return ;
  // }
  // memset(f, 0, sizeof(f));
  // memset(lst, 0, sizeof(lst));
  // f[2][2] = 1;
  // for(int i = 3; i <= m; i++) {
  //   if(a[i] == b[i]) f[i][i] = 1;
  //   else break;
  // }
  // for(int i = 2; i < n; i++) {
  //   for(int j = 2; j <= min(i, m - 1); j++) {
  //     if(!f[i][j]) continue;
  //     if(m == 3) {
  //       for(int k = i + 1; k <= n; k++) {
  //         if(!((k - i) % 3)) continue;
  //         if((pre[k] ^ pre[i]) != b[j + 1]) continue;
  //         if(!f[k][j + 1]) {
  //           f[k][j + 1] = 1;
  //           lst[k][j + 1] = i;
  //         }
  //       }
  //     } else {
  //       for(int k = i + 4; k <= n; k += 6) {
  //         if((k - i) & 1) continue;
  //         if((pre[k] ^ pre[i]) != b[j + 1]) continue;
  //         if(!f[k][j + 1]) {
  //           f[k][j + 1] = 1;
  //           lst[k][j + 1] = i;
  //         }
  //       }
  //     }
  //   }
  // }
  // for(int i = n; i >= 1; i -= 3) {
  //   if(f[i][m]) {
  //     cout << "Yes\n";
  //     for(int j = 1; j <= n - m; j++) cout << "1 ";
  //     cout << "\n";
  //     return ;
  //   }
  // }
  // cout << "No\n";
}

}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  int c, t;
  cin >> c >> t;
  if((c == 1) || (c == 2)) {
    while(t--) SubTask1::Solve();
  } else if((c >= 3) && (c <= 6)) {
    while(t--) SubTask2::Solve();
  } else if((c >= 7) && (c <= 11)) {
    // while(t--) SubTask3::Solve();
  }
  return 0;
}