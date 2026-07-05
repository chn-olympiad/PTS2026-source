#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int> ;

const int kN = 205, kL = 2005;
int n, k;
string s;
int fail[kN];
int val[kN];
tuple<int, int, int, int> val2[kN][2];

ll H(int c, int t) {
  return c * 2026030711ll + (t + 1919810);
}
pii HH(ll x) {
  return pii {x / 2026030711, x % 2026030711 - 1919810};
}
__gnu_pbds::gp_hash_table<ll, bool> mem[kN][2];
__gnu_pbds::gp_hash_table<ll, tuple<int, int, int, ll>> f[kL][kN][2];

void Solve() {
  cin >> n >> k >> s;
  s = " " + s;
  for(int i = 2, x = 0; i <= n; i++) {
    while(x && (s[x + 1] != s[i])) x = fail[x];
    fail[i] = (x += (s[x + 1] == s[i]));
  }
  for(int p = 0; p <= n; p++) {
    val[p] = 0;
    for(int k = 1; k <= p; k++) {
      string tmp = " " + s.substr(p - k + 1, k);
      if(tmp < s) val[p] += k;
      else {
        int lcp = 0;
        while((lcp < n) && (s[lcp + 1] == tmp[lcp + 1])) lcp++;
        val[p] += min(lcp, n - 1);
      }
    }
  }
  for(int p = 0; p <= n; p++) {
    for(int nv : {0, 1}) {
      char ch = nv + '0';
      int np = p;
      int ac = 0, at1 = 0, at2 = 0;
      while(np && ((np == n) || (s[np + 1] != ch))) {
        for(int k = fail[np] + 1; k <= np; k++) {
          string tmp = " " + s.substr(p - k + 1, k) + ch;
          if(tmp < s) {
            ac++;
            at1++;
            at2 -= k;
          } else {
            int lcp = 0;
            while((lcp < n) && (tmp[lcp + 1] == s[lcp + 1])) lcp++;
            at2 -= min(lcp, n - 1);
          }
        }
        np = fail[np];
      }
      if(s[np + 1] > ch) {
        ac++;
        at1++;
      } else if(s[np + 1] == ch) np++;
      val2[p][nv] = make_tuple(np, ac, at1, at2);
    }
  }
  for(int i = 0; i <= n; i++) {
    for(int j : {0, 1}) {
      mem[i][j] = __gnu_pbds::gp_hash_table <ll, bool> ();
    }
  }
  for(int i = 0; i < kL; i++) {
    for(int j = 0; j < kN; j++) {
      for(int k : {0, 1}) {
        f[i][j][k] = __gnu_pbds::gp_hash_table <ll, tuple<int, int, int, ll>> ();
      }
    }
  }
  f[0][0][0][H(0, 0)] = make_tuple(0, 0, 0, 0);
  int chk_st = 0, tra_st = 0;
  for(int i = 0; i + 1 < kL; i++) {
    // cerr << "--------- work i = " << i << " ---------" << endl;
    // cerr << chk_st << " " << tra_st << endl;
    bool found = 0;
    int x, y, pc, pt;
    for(int p = 0; p <= n; p++) {
      for(auto tt : f[i][p][1]) {
        int c, t;
        tie(c, t) = HH(tt.first);
        chk_st++;
        int cur = c * i - t + val[p];
        if(cur == k) {
          x = p;
          y = found = 1;
          pc = c, pt = t;
          break;
        }
      }
      if(found) break;
      // if(i == 30)
      // for(int occ : {0, 1}) {
      //   for(auto tt : f[i][p][occ]) {
      //     int c, t;
      //     tie(c, t) = HH(tt.first);
      //     cerr << "(" << i << ", " << p << ", " << occ << ", " << c << ", " << t << "): " << i * c + t << "\n";
      //   }
      // }
      for(int nv : {0, 1}) {
        auto tmp = val2[p][nv];
        int np = get<0> (tmp);
        int ac = get<1> (tmp);
        int at = get<2> (tmp) * i + get<3> (tmp);
        if(ac * (i + 1) - at > k) continue;
        for(int occ : {0, 1}) {
          if(f[i][p][occ].empty()) continue;
          for(auto tt : f[i][p][occ]) {
            tra_st++;
            int c, t;
            tie(c, t) = HH(tt.first);
            int nc = c + ac;
            int nt = t + at;
            if(nc * (i + 1) - nt > k) continue;
            if(!occ && (nc * (i + n - np) - nt + val[np] > k)) continue;
            int vv = nc * i - nt;
            ll hh = H(nc, vv);
            if(!mem[np][occ | (np == n)][hh]) {
            // cerr << "(" << c << ", " << t << "): -> (" << i + 1 << ", " << np << ", " << (occ | (np == n)) << ", " << nc << ", " << nt << ")" << endl;
              f[i + 1][np][occ | (np == n)][H(nc, nt)] = make_tuple(p, occ, nv, tt.first);
              mem[np][occ | (np == n)][hh] = 1;
            }
          }
        }
      }
    }
    // cerr << endl;
    if(!found) continue;
    string res;
    for(int j = i; j; j--) {
      int lx, ly, lv;
      ll lm;
      tie(lx, ly, lv, lm) = f[j][x][y][H(pc, pt)];
      res += char(lv + '0');
      x = lx, y = ly;
      tie(pc, pt) = HH(lm);
    }
    reverse(res.begin(), res.end());
    cout << res << "\n";
    cerr << chk_st << " " << tra_st << endl;
    // int num = 0;
    // for(int l = 0; l < res.size(); l++) {
    //   for(int r = l; r < res.size(); r++) {
    //     string tmp = res.substr(l, r - l + 1);
    //     if(tmp < s.substr(1)) num++;
    //   }
    // }
    // cerr << num << endl;
    // assert(num == k);
    return ;
  }
  cout << "Impossible\n";
  cerr << chk_st << " " << tra_st << endl;
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(0), cin.tie(0);
  int c, t;
  cin >> c >> t;
  while(t--) Solve();
  return 0;
}