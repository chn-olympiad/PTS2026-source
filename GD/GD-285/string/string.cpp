#include<iostream>
#include<cstdio>
#include<string>

using namespace std;
typedef long long ll;

const int mod = 998244353;
int c, t, n, k; string s, ans; bool fg;

void dfs(string t){
	if(t.size() > 15) return;
	int cnt = 0, cnt2 = 0;
	for(int i = 0; i < (int)t.size(); i++){
		for(int j = i; j < (int)t.size(); j++){
			if(t.substr(i, j-i+1) < s) cnt++;
			else if(t.substr(i, j-i+1) == s) cnt2 = 1;
		}
	}
	if(cnt == k && cnt2 > 0){
		ans = t;
		fg = 1;
		return;
	}
	t.push_back('0');
	dfs(t);
	if(fg) return;
	t.pop_back();
	t.push_back('1');
	dfs(t);
	if(fg) return;
	t.pop_back();
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	while(t--){
		cin >> n >> k >> s;
		ans = "Impossible"; fg = 0;
		dfs("");
		cout << ans << '\n';
	}
	return 0;
}
