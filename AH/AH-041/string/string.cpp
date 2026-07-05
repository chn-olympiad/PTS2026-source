#include<iostream>
#include<cstring>
//#include<bits/extc++.h>
using namespace std;
string s;
int c, t, n, k;
string Ans;
void Dfs(int Idx, string Moka) {
	if ((int)Ans.size() != 0 && (int)Ans.size() <= (int)Moka.size()) return ;
	if (Idx > 2) {
		int Cnt = 0;
		for (int len = 1; len <= Idx; len++)
			for (int i = 0; i + len <= Idx; i++) {
				string Tmp = Moka.substr(i, len);
				if (Tmp == "\0" || (int)Tmp.size() != len) continue;
				if (Tmp < s) ++Cnt;//, cout << Tmp << ' ' << Moka << '\n';
				
			}
		if (Cnt == k) {
			if ((int)Ans.size() == 0) Ans = Moka;
			else if ((int)Ans.size() > (int)Moka.size()) Ans = Moka;
		}
		if (Idx > 15)
		return ;
	}
	Dfs(Idx + 1, Moka + '0');
	Dfs(Idx + 1, Moka + '1');
	return ;
}
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin >> c >> t;
	while (t--) {
		Ans = "";
		cin >> n >> k >> s;
		if (0 <= c && c <= 3) {
			string S;
			Ans = S;
			Dfs(1, S);
			if ((int)Ans.size() > 0) cout << Ans << '\n';
			else cout << "Impossible\n";
		} else {
			cout << "Impossible\n";
		}
	}
	return 0;
}
