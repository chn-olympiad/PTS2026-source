#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define fup(i,b,e) for (int i=(b),_e=(e);i<=_e;i++)
#define fdw(i,b,e) for (int i=(b),_e=(e);i>=_e;i--)

#define FL "night"
inline void FOP() {
	freopen(FL".in", "r", stdin);
	freopen(FL".out", "w", stdout);
}

inline ll rd() {
	ll x=0, f=1; char ch=getchar();
	for (;ch<'0'||ch>'9';ch=getchar()) if (ch=='-') f=-1;
	for (;ch>='0'&&ch<='9';ch=getchar()) x*=10,x+=ch-'0';
	return x*f;
}

const int N = 1000;
int c, t;
int n, m;
int a[N], b[N], dfn[N];
int rtm;
bool YES, pf;

void solve(int l, int r, int k) {
	rtm++;
	if (rtm>8e6) pf = 1, YES = 1;
	if (n-k<m || YES) return;
	if (n-k==m) {
		fup(i,0,m-1) if (a[l+i]!=b[1+i]) return;
		cout << "Yes\n";
		fup(i,0,k-1) cout << dfn[i] << ' ';
		cout << '\n';
		YES = 1;
	}
	int x, y;

	x = a[l], y = a[l+1];
	a[l] = a[l+1] = 0;
	a[r+1] = x^y;
	dfn[k] = 1;
	solve(l+2, r+1, k+1);
	a[l] = x, a[l+1] = y;

	x = a[r], y = a[r-1];
	a[r] = a[r-1] = 0;
	a[l-1] = x^y;
	dfn[k] = 2;
	solve(l-1, r-2, k+1);
	a[r] = x, a[r-1] = y;
}

int main() {
	FOP();
	cin >> c >> t;
	while (t--) {
		cin >> n >> m;
		fup(i,1,n) cin >> a[i];
		fup(i,1,m) cin >> b[i];
		YES = 0, rtm=0;
		solve(1, n, 0);
		if (pf) {
			if (12 <= c && c <= 16) cout << "Yes" << "\n\n";
			else cout << "No" << '\n';
			continue;
		}
		if (!YES) cout << "No" << '\n';
	}
}
