#include <bits/stdc++.h>
#define int long long
using namespace std;
int c, n, k;
string s, pre, nxt, ans;
void dfs(int len){
	string cur = pre + s + nxt;
	int cnt = 0;
	for(int l = 0; l < len; l ++){
		string sub = "";
		for(int r = l; r < len; r ++){
			sub += cur[r];
			if(sub < s) cnt ++;
			else break;
		}
	}
	if(cnt == k) ans = cur;
	if(len >= 15) return;
	if(ans != "#") return;
	nxt += '0';
	dfs(len + 1);
	if(ans != "#") return;
	nxt.back() = '1';
	dfs(len + 1);
	nxt.pop_back();
	if(ans != "#") return;
	pre += '0';
	dfs(len + 1);
	if(ans != "#") return;
	pre.back() = '1';
	dfs(len + 1);
	pre.pop_back();
	if(ans != "#") return;
}
void solve(){
	cin >> n >> k >> s;
	if(c <= 3){
		pre = nxt = "";
		ans = "#";
		dfs(n);
		if(ans == "#") cout << "Impossible\n";
		else cout << ans << "\n";
		return;
	}
	cout << "Impossible\n";
}
signed main(){
	freopen("string.in" , "r", stdin );
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int t; cin >> c >> t;
	while(t --) solve();
	return 0;
}

