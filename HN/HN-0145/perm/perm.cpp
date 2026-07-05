#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 5;

int dis, ans[N], dddddd;

bool vis[N];

map<pair<int, int>, int> mp;

void init(int c, int t) {
  if (c <= 8 || c >= 13) {
    dis = 1;
  }
  if (c <= 10 && c>=9) {
    dis= 2;
  }
  if(c<= 12 && c>=11) {
    dis = 3;
  }
  return;
}

int OE(int l, int r) {
  if (mp.count({l,r})) {
    return mp[{l,r}];
  }
  return mp[{l,r}] = query(l - 1, r - 1);
}

int get_d(int sx, int ex, int n, int val) {
  int l = ex, r = n;
  while (l <= r) {
    int mid = (l + r) / 2;
    int o = OE(sx, mid);
    if (o > val) {
      r = mid - 1;
    } else {
      l = mid + 1;
    }
  }
  return l;
}

int G(int sx, int ex, int n, int val) {
  int l = 1, r = sx;
  while (l <= r) {
    int mid = (l + r) / 2;
    int o = OE(mid, ex);
    if (o > val) {
      l = mid + 1;
    } else {
      r = mid - 1;
    }
  }
  return r;
}

std::vector<int> D(int n) {
  int id = dddddd;
  if (id == 0) {
    id = get_d(1, 1, n, 0);
  }
  ans[id] = 0;
  vis[0] = 1;
  int iodd = id - 1, jd = id + 1, cnt = 1;
  int sx = id, ex = id;
  bool flag = 0;
  for (; sx != 1 || ex != n;) {
    if (flag == 0) {
      int o = get_d(sx, ex + 1, n, cnt);
      if (o == n + 1) {
        flag = 1;
      } else {
        ans[o] = cnt;
        vis[cnt] = 1;
        int val = mp[{sx, o}];        
        for (int e = cnt + 1; e < val; e++) {
          for (; ans[jd] != -1 && jd <= o; jd++) {
          } 
          for (; ans[iodd] != -1 && iodd >= sx; iodd--) {
          }
          if (jd <= o) {
            ans[jd] = e;
          } else {
            ans[iodd] = e;
          }
          vis[e] = 1;
        }
        ex = o;
        cnt = val;
      }
    } else {
      int o = G(sx - 1, ex, n, cnt);
      if (o == 0) {
        flag = 0;
      } else {
        ans[o] = cnt;
        vis[cnt] = 1;
        int val = mp[{o, ex}];
        for (int e = cnt + 1; e < val; e++) {
          for (; ans[jd] != -1 && jd <= ex; jd++) {
          } 
          for (; ans[iodd] != -1 && iodd >= o; iodd--) {
          }
          if (jd <= ex) {
            ans[jd] = e;
          } else {
            ans[iodd] = e;
          }
          vis[e] = 1;
        }
        sx = o;
        cnt = val;
      }
    }
  }
  vector<int> v;
  for (int i = 1, o = 0; i <= n; i++) {
    for (; vis[o]; o++) {
    }
    if (ans[i] == -1) {
      ans[i] = o;
      vis[o] = 1;
    }
  }
  for (int i = 1; i <= n; i++) {
    v.push_back(ans[i]);
  }
  return v;
}

std::vector<int> E(int n) {
  int id = get_d(1, 1, n, 0);
  ans[id] = 0;
  int sx = id - 1, ex = id + 1, tmp = 1;
  for (; sx >= 1 || ex <= n; tmp++) {
    int cnt = OE(sx + 1, ex);
    if (cnt == tmp + 1) {
      ans[ex] = tmp;
      ex++;
    } else {
      ans[sx] = tmp;
      sx--;
    }
  }
  vector<int> v;
  for (int i = 1; i <= n; i++) {
    v.push_back(ans[i]);
  }
  return v;
}

std::vector<int> perm(int n) {
  mp.clear();
  for (int i = 0; i <= n; i++) {
    ans[i] = -1;
    vis[i] = 0;
  }
  if (dis == 1) {
    return D(n);
  } 
  if (dis == 2) {
    dddddd = 1;
    return D(n);
  }
  if (dis == 3) {
    return E(n);
  }
  return D(n);
}
