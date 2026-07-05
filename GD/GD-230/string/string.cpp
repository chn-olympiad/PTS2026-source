#include <bits/stdc++.h>
#define F(i, l, r) for (int i = l; i <= r; i ++)
#define G(i, r, l) for (int i = r; i >= l; i --) 
using namespace std;
typedef long long LL;

template <typename T>
void Fmax(T &x, T y) { x = x < y ? y : x; }
template <typename T>
void Fmin(T &x, T y) { x = x > y ? y : x; }

int read() {
  int x = 0, p = 0;
  char c = getchar();
  while (c < '0' || c > '9')
  	p ^= (c == '-'), c = getchar();
  while ('0' <= c && c <= '9')
  	x = x * 10 + c - '0', c = getchar();
  return (p ? -x : x); 
}

const int N = 2007, MOD = 998244353;

auto fplus = [](int x, int y) { return x + y < MOD ? x + y : x + y - MOD; };
auto fminus = [](int x, int y) { return x < y ? x - y + MOD : x - y; };
auto Fplus = [](int &x, int y) { x = fplus(x, y); };
auto Fminus = [](int &x, int y) { x = fminus(x, y); };
int fpow(int x, int y = MOD - 2) {
  int ans = 1;
  for (; y; x = (LL) x * x % MOD, y >>= 1)
  	if (y & 1) ans = (LL) ans * x % MOD;
  return ans;
}

string s, t, lpy[N];
int n, k, val[N], dp[N][N], lst[N][N];

int chk() {
  bool fl = 0;
  F(i, 0, (int) t.size() - (int) s.size())
   if (t.substr(i, s.size()) == s) fl = 1;
  if (!fl) return -1;
  int cnt = 0;
  F(i, 0, t.size() - 1)
  	F(j, 1, t.size() - i)
  	  if (t.substr(i, j) < s) cnt ++;
  return cnt;
}

void sol1() {
  for (int i = 1; i <= 15; i ++)
  	for (int j = 0; j < (1 << i); j ++) {
  	  t = "";
	  for (int o = 0; o < i; o ++)
	  	t += (char)(((j >> o) & 1) + '0'); 
	  if (chk() == k) return cout << t << '\n', void();
	}
  cout << "Impossible\n";
}

void sol2() {
  if (n == 1 || k < n) return cout << "Impossible\n", void();
  for (int i = 1; i <= k; i ++) {
  	if (i < n) val[i] = i * (i + 1) / 2;
  	else val[i] = (n - 1) * (2 * i - n + 2) / 2;
  }
  memset(dp, 0x3f, sizeof dp), dp[k + 1][0] = 0;
  G(i, k, 1) {
  	F(j, 0, k) {
  	  dp[i][j] = dp[i + 1][j], lst[i][j] = 1;
  	  if (j >= val[i] && dp[i][j - val[i]] + i + 1 < dp[i][j])
  	  	dp[i][j] = dp[i][j - val[i]] + i + 1, lst[i][j] = 0;
  	}
  	if (i == n) dp[i][0] = 1e9;
  }
  if (dp[1][k] >= 1e9) return cout << "Impossible\n", void();
  t = "";
  int a = 1, b = k;
  while (b) {
  	if (lst[a][b]) a ++;
  	else {
  	  F(i, 1, a) t += "0";
  	  b -= val[a];
  	  if (b) t += "1";
	}
  }
  cout << t << '\n';
}

map<string, int> mp;
vector<int> f[1300][N][2];
int cnt, len[N], to[N][2];

void sol3() {
  bool fl = 1;
  for (char c : s) fl &= (c == '0');
  if (fl) return sol2();
  mp.clear();
  lpy[cnt = 1] = "", mp[""] = 1;
  F(i, 0, n - 1) F(j, 1, n - i) {
  	t = s.substr(i, j);
  	if (mp.find(t) == mp.end())
	  lpy[mp[t] = ++ cnt] = t;
  }
  F(i, 1, cnt) {
  	G(j, lpy[i].size(), 0)
	  if (lpy[i].substr(0, j) == s.substr(0, j)) {
  	  	if (j == lpy[i].size() && j == n) len[i] = n - 1;
  	  	else len[i] = (s[j] == '0' ? j : -1);
  	  	break;
	  }
	auto sol = [&](int x) {
	  t = (char)(x + '0') + lpy[i];
	  G(j, t.size(), 0)
	  	if (mp.find(t.substr(0, j)) != mp.end()) {
	  	  to[i][x] = mp[t.substr(0, j)];
	  	  break;
		}
	};
	sol(0), sol(1);
  }
  int id = mp[s];
  F(i, 1, cnt) F(j, 0, k) F(o, 0, 1)
  	f[i][j][o] = vector<int>(max(4000 / n + 1, 100), 0);
  f[1][0][0][0] = 1;
  F(L, 1, max(4000 / n, 99)) {
  	F(i, 1, cnt) F(j, 0, k) F(o, 0, 1) if (f[i][j][o][L - 1]) F(p, 0, 1) {
  	  int _i = to[i][p];
	  int _j = j + (len[_i] == -1 ? L : len[_i]);
	  int _o = o | (_i == id);
	  if (_j <= k) f[_i][_j][_o][L] = 1;
	}
	F(u, 1, cnt) if (f[u][k][1][L]) {
	  int _i = u, _j = k, _o = 1;
	  t = "";
	  G(v, L, 1) {
	  	bool flg = 0;
  		F(i, 1, cnt) if (!flg)
		  F(o, 0, 1) if (!flg) F(p, 0, 1) {
  	 	  	int i_ = to[i][p];
	  	  	int j = _j - (len[_i] == -1 ? v : len[_i]);
	      	int o_ = o | (_i == id);
	      	if (i_ == _i && j >= 0 && o_ == _o && f[i][j][o][v - 1]) {
	      	  t += (char)('0' + p);
	      	  _i = i, _j = j, _o = o, flg = 1;
	      	  break;
		    }
	      }
	  }
	  cout << t << '\n';
	  return ;
	}
  }
  cout << "Impossible\n";
}

int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  int c = read(), T = read();
  while (T --) {
  	n = read(), k = read(), cin >> s;
  	if (c <= 3) sol1();
  	else if (c <= 6) sol2();
  	else sol3();
  }
  return 0;
}

