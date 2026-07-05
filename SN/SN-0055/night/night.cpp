#include<bits/stdc++.h>
using namespace std;
constexpr int N = 257;
int n, m;
int a[N], b[N];
bool check0() {
	for(int i = n; i > 1; --i) a[i - 1] ^= a[i];
	return a[1] == b[1];
}
bool check1() {
	if((n - m) % 3) return false;
	for(int i = n; i > m; i -= 3) a[i - 3] ^= a[i - 2] ^ a[i - 1] ^ a[i];
	for(int i = 1; i <= m; ++i) if(a[i] != b[i]) return false;
	return true;
}
void solve() {
	for(int bb = 0; bb < (1 << (n - m)); ++bb) {
		static int tmp[N << 2]; memcpy(tmp + n + 1, a + 1, n << 2);
		int ll = n + 1, rr = n + n;
		for(int i = 0; i < n - m; ++i)
			if(bb >> i & 1) tmp[--ll] = tmp[rr] ^ tmp[rr - 1], rr -= 2;
			else tmp[++rr] = tmp[ll] ^ tmp[ll + 1], ll += 2;
		bool flag = true;
		for(int i = 1; i <= m; ++i) if(tmp[ll + i - 1] != b[i]) {flag = false; break;}
		if(flag) {
			cout <<"Yes\n";
			for(int i = 0; i < n - m; ++i) cout <<(bb >> i & 1) + 1 <<' ';
			cout <<'\n';
			return;
		}
	}
	cout <<"No\n";
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int C, T; cin >>C >>T;
	while(T--) {
		cin >>n >>m;
		for(int i = 1; i <= n; ++i) cin >>a[i];
		for(int i = 1; i <= m; ++i) cin >>b[i];
		if(C == 3) {
			if(check0()) {
				cout <<"Yes\n";
				for(int i = n; i > 1; --i) cout <<"1 ";
				cout <<'\n';
			}
			else cout <<"No\n";
		}
		else if(7 <= C && C <= 11) {
			if(check1()) {
				cout <<"Yes\n";
				for(int i = n; i > m; i -= 3) cout <<"2 2 1 ";
				cout <<'\n';
			}
			else cout <<"No\n";
		}
		else solve();
	}
	return 0;
}
