#include <bits/stdc++.h>
using namespace std;
#define LJY main
#define within :
#define For(i, j, k) for(int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for(int i = (j); i >= (k); i--)
typedef long long ll;
const int N = 155, tK = 305, K = 2005, S = 64;
int read() {
  char ch = getchar(); int x = 0, f = 1;
  while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
  while(ch >= '0' && ch <= '9') x = x * 10 + ch - '0', ch = getchar();
  return x * f;
}
int TestCase;
int n, k; string ps; char s[N], ans[K]; int kmp[N], nxt[N][2]; pair<int, int> val[N][2], pval[N];
bitset<K> f[tK][N][S][2];
pair<int, int> calc(string t) {
  int len = t.size(); pair<int, int> res = {0, 0};
  For(i, 0, len - 1) {
    string tmp = "";
    For(j, i, len - 1) {
      tmp += t[j];
      if(j >= len - n) res.second += (tmp < ps);
    } if(i < len - kmp[n] && tmp < ps) res.first++;
  } return res;
}
bool check() {For(i, 1, n) if(s[i] == '1') return 0; return 1;}
void solve0() {
  // cerr << "$$" << endl;
  static int f[3005], prev[3005];
  if(n * (n - 1) / 2 > k || (n == 1 && k)) {puts("Impossible"); return;}
  if(n == 1 && !k) {printf("%s", s + 1); return;}
  memset(f, 0x3f, sizeof(f));
  for(int i = n; (i + i - n + 2) * (n - 1) / 2 <= k; i++) {
    int val = (i + i - n + 2) * (n - 1) / 2;
    f[val] = i, prev[val] = i;
  } For(i, 1, k) {
    For(j, 1, n - 1) if(i + j * (j + 1) / 2 <= k)
      if(f[i] + j + 1 < f[i + j * (j + 1) / 2])
        f[i + j * (j + 1) / 2] = f[i] + j + 1, prev[i + j * (j + 1) / 2] = j;
    For(j, n, k) {
      if(i + (j + j - n + 2) * (n - 1) / 2 > k) break;
      int to = i + (j + j - n + 2) * (n - 1) / 2;
      if(f[to] > f[i] + j + 1) f[to] = f[i] + j + 1, prev[to] = j;
    } 
  } vector<int> ans;
  // cerr << f[k] << endl;
  // if(f[k] > 1e9) {puts("Impossible"); return;}
  for(int x = k; x; ) {
    For(i, 1, prev[x]) ans.emplace_back(0);
    if(prev[x] < n) x -= prev[x] * (prev[x] + 1) / 2;
    else x -= (prev[x] + prev[x] - n + 2) * (n - 1) / 2;
    ans.emplace_back(1);
  } ans.pop_back();
  for(int x within ans) printf("%d", x); puts("");
}
void ljy() {
  // cerr << "$$$$ :::: $$$$" << endl;
  n = read(); k = read(); scanf("%s", s + 1);
  if(check()) {solve0(); return;}
  memset(val, 0, sizeof(val)); memset(ans, 0, sizeof(ans)); memset(kmp, 0, sizeof(kmp)); memset(nxt, 0, sizeof(nxt));
  ps.resize(n); For(i, 0, n - 1) ps[i] = s[i + 1];
  For(i, 0, tK - 1) For(j, 0, n - 1) For(p, 0, S - 1) For(t, 0, 1) f[i][j][p][t].reset();
  f[0][0][0][0][0] = 1;
  For(i, 2, n) {
    int p = kmp[i - 1]; while(p && s[p + 1] != s[i]) p = kmp[p];
    if(s[p + 1] == s[i]) p++; kmp[i] = p;
  } nxt[0][s[1] - '0'] = 1; nxt[0]['1' - s[1]] = 0;
  For(i, 1, n - 1) {
    nxt[i][s[i + 1] - '0'] = (i == n - 1 ? nxt[kmp[i]][s[i + 1] - '0'] : i + 1);
    nxt[i]['1' - s[i + 1]] = nxt[kmp[i]]['1' - s[i + 1]];
  }
  // For(i, 0, n - 1) cerr << nxt[i][0] << ' ' << nxt[i][1] << endl;
  For(i, 0, n - 1) {
    For(j, 0, 1) {
      For(k, 1, i + 1) {
        string t = ""; For(p, k, i) t += s[p]; t += j + '0';
        if(t < ps) {
          if(k <= i - nxt[i][j] + 1) val[i][j].first++;
          else val[i][j].second++;
        }
      }
      // cerr << "get nxt, val: " << i << ' ' << j << ' ' << nxt[i][j] << ' ' << val[i][j].first << ' ' << val[i][j].second << endl;
    }
    string t = ""; For(k, 1, i) t += s[k]; For(k, 1, n) t += s[k];
    pval[i] = calc(t);
    // cerr << "get pval: " << i << ' ' << t << ' ' << pval[i].first << ' ' << pval[i].second << endl;
  }
  For(i, 0, tK - 2) For(j, 0, n - 1) For(p, 0, S - 1) {
    For(op, 0, 1) For(x, 0, 1) {
      auto [y, t] = val[j][x];
      int ni = i + 1, nj = nxt[j][x], np = p + y;
      // if(i == 1 && j == 0 && p == 1 && op == 0 && x == 1) cerr << ni << ' ' << nj << ' ' << np << endl;
      if(np < S && np + t <= k) f[ni][nj][np][op] |= f[i][j][p][op] << (np + t);
    } auto [y, t] = pval[j];
    // if(i == 2 && j == 1 && p == 1) cerr << y << ' ' << t << ' ' << p * n + t << ' ' << f[i][j][p][0][2] << endl;
    if(p + y < S && i + n < tK && p * n + t <= k) f[i + n][kmp[n]][p + y][1] |= f[i][j][p][0] << (p * n + t);
  }
  // cerr << f[1][0][1][0][1] << endl;
  // cerr << "finish dp" << endl;
  For(i, n, tK - 1) For(j, 0, n - 1) For(p, 0, S - 1) if(f[i][j][p][1][k]) {
    int I = i, J = j, P = p, OP = 1, K = k;
    while(I) {
      // cerr << "Now: " << I << ' ' << J << ' ' << P << ' ' << OP << ' ' << K << endl;
      bool flg = 0;
      For(j, 0, n - 1) if(!flg) For(p, 0, S - 1) if(!flg) For(x, 0, 1) if(!flg) {
        auto [y, t] = val[j][x];
        int nj = nxt[j][x], np = p + y, nf = np + t;
        if(nj == J && np == P && K >= nf && f[I - 1][j][p][OP][K - nf]) {
          ans[I] = x + '0'; I = I - 1; J = j; P = p; K -= nf; flg = 1; break;
        }
      } if(!flg && OP) {
        For(i, I - n + 1, I) ans[i] = s[i - (I - n + 1) + 1];
        For(j, 0, n - 1) if(!flg) For(p, 0, S - 1) if(!flg) For(x, 0, 1) if(!flg) {
          auto [y, t] = pval[j];
          int nj = kmp[n], np = p + y, nf = p * n + t;
          if(nj == J && np == P && K >= nf && f[I - n][j][p][0][K - nf]) {
            I = I - n; J = j; P = p; K -= nf; OP = 0; flg = 1; break;
          }
        }
      }
    } For(t, 1, i) putchar(ans[t]); puts("");
    return;
  } puts("Impossible");
}
signed LJY() {
  freopen("string.in", "r", stdin); freopen("string.out", "w", stdout);
  TestCase = read(); int T = read(); while(T--) ljy();
}