#include<bits/stdc++.h>
using namespace std;
constexpr int N = 2e2 + 7, M = 3e3 + 7;
int n, m;
string s;
bool cmp(string a, string b) {
	const int as = a.size(), bs = b.size();
	for(int i = 0; i < max(as, bs); ++i)
		if(a[i] < b[i]) return true;
		else if(a[i] > b[i]) return false;
	return as < bs;
}
bool check(string ns) {
	const int nn = ns.size();
	int res = 0;
	for(int i = 0; i < nn; ++i) {
		string ss = "";
		for(int j = i; j < nn; ++j) ss += ns[j], res += cmp(ss, s);
	}
	return res == m;
}
void solve() {
	if(check(s)) return cout <<s <<'\n', void();
	for(int i = 1; i <= 10; ++i) {
		for(int b = 0; b < (1 << i); ++b) {
			for(int j = 0; j <= i; ++j) {
				string s0 = "", s1 = "";
				for(int k = 0; k < j; ++k) s0 += (b >> j & 1) + '0';
				for(int k = j; k < i; ++k) s1 += (b >> j & 1) + '0';
				if(check(s0 + s + s1)) return cout <<s0 + s + s1 <<'\n', void();
			}
		}
	}
	cout <<"Impossible\n";
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int C, T; cin >>C >>T;
	while(T--) {
		cin >>n >>m >>s;
		solve();
	}
	return 0;
}
