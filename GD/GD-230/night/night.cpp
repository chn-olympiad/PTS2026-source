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

const int N = 257, MOD = 998244353;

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

int n, m, a[N], b[N];

void sol1() {
  int lpy = 0;
  F(i, 1, n) lpy ^= a[i];
  if (lpy != b[1]) {
  	cout << "No\n";
  	return ;
  } 
  cout << "Yes\n";
  F(i, 1, n - 1) cout << 1 << ' ';
  cout << '\n';
}
deque<int> d;
void sol2() {
  F(i, 0, (1 << n - m) - 1) {
  	d.clear();
  	F(j, 1, n) d.push_back(a[j]);
  	F(j, 0, n - m - 1) {
  	  if ((i >> j) & 1) {
  	  	int x = d.back(); d.pop_back();
  	  	int y = d.back(); d.pop_back();
  	  	d.push_front(x ^ y);
	  } else {
	  	int x = d.front(); d.pop_front();
	  	int y = d.front(); d.pop_front();
	  	d.push_back(x ^ y);
	  }
	}
	bool fl = 1;
	F(j, 1, m) fl &= (d[j - 1] == b[j]);
	if (fl) {
	  cout << "Yes\n";
	  F(j, 0, n - m - 1)
		cout << ((i >> j) & 1) + 1 << ' ';
	  cout << '\n';
	  return ;
	}
  }
  cout << "No\n";
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  int c = read(), T = read();
  while (T --) {
	n = read(), m = read();
  	F(i, 1, n) a[i] = read();
  	F(i, 1, m) b[i] = read();
  	if (c == 3) sol1();
  	else sol2();
  }
  return 0;
}

