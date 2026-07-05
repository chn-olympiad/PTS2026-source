#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 7;
int c, n, m, cnt[N];

signed main(){
	ios::sync_with_stdio(0), cin.tie(0);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for(int i = 1; i < n; i++){
		int u, v; cin >> u >> v;
		++cnt[u], ++cnt[v];
	}
	int x;
	for(int i = 1; i <= n; i++){
		if(cnt[i] == n - 1) x = i;
	}
	cin >> m;
	while(m--){
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		vector<int> a, b;
		if(!ox) a = {s};
		else{
			if(s == x || t == x) a = {s, t};
			else a = {s, t, x};
		}
		if(!oy) b = {t};
		else{
			if(s == x || t == x) b = {s, t};
			else b = {s, t, x};
		}
		int cnt = 0;
		for(int i : a){
			for(int j : b){
				if(i == x){
					if(j == x) ++cnt;
					else cnt += r >= 2;
				}else{
					if(j == i) ++cnt;
					else if(j == x) cnt += r >= 2;
					else cnt += r >= 3;
				}
			}
		}
		cout << cnt << '\n';
	}
	return 0;
}
