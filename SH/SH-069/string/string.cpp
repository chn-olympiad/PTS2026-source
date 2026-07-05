#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll n, k;
string s;
namespace SOLVEBF {
	ll f[20]; bool OOO;
	void dfs(ll x, ll c) {
		if (OOO) return;
		if (x > c) {
			string t; bool ok = false;
			for (int i = 1; i <= c; ++i) t += (char)(f[i] + '0');
			for (int i = 0; i + n - 1 < (ll)t.size(); ++i) {
				string g;
				for (int j = i; j <= i + n - 1; ++j) g += t[j];
				ok |= (g == s);
			}
			if (!ok) return;
			ll cT = 0;
			for (int i = 0; i < (ll)t.size(); ++i)
				for (int j = i; j < (ll)t.size(); ++j) {
					string g;
					for (int k = i; k <= j; ++k) g += t[k];
					cT += (g < s);
				}
			if (cT == k) {
				OOO = true;
				cout << t << "\n";
			}
			return;
		}
		f[x] = 0; dfs(x + 1, c);
		f[x] = 1; dfs(x + 1, c);
	}
}
void solveBF() {
	using namespace SOLVEBF;
	OOO = false;
	for (int i = s.size(); i <= 15; ++i) {
		dfs(1, i);
		if (OOO) return;
	}
	cout << "Impossible\n";
}
bool zer() {
	for (int i = 0; i < (ll)s.size(); ++i)
		if (s[i] != '0') return false;
	return true;
}
void solve0() {
	string ans = s; k -= n * (n + 1) / 2;
	while (k >= n * (n + 1) / 2) ans += '0', k -= n * (n + 1) / 2;
	for (int i = n - 1; i > 0; --i) {
		while (k >= i * (i + 1) / 2) {
			ans += '1';
			for (int j = 1; j <= i; ++j) ans += '0';
			k -= i * (i + 1) / 2;
		}
	}
	cout << ans << "\n";
}
int main() {
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);
	ll _; cin >> _ >> _;
	while (_--) {
		cin >> n >> k >> s;
		if (n <= 15) solveBF();
		else if (zer()) solve0();
	}
	return 0;
}
