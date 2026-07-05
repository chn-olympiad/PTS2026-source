#include <bits/stdc++.h>
using namespace std;
int c, n, q;
vector<int> g[100005];

namespace Subtask1{
	int ju;
	bool check(int x, int y, int rk){
		int qwq = 0;
		if(x == ju){
			if(y == ju) qwq = 1;
			else qwq = 2;
		} else {
			if(y == x) qwq = 1;
			else if(y == ju) qwq = 2;
			else qwq = 3;
		}
		return (qwq <= rk);
	}
	
	void solve(){
		for(int i = 1; i < n; i++){
			int x, y;
			cin >> x >> y;
			g[x].push_back(y);
			g[y].push_back(x);
		}
		
		for(int i = 1; i <= n; i++) if((int)g[i].size() == n - 1) ju = i;
		
		cin >> q;
		while(q--){
			int s, t, opx, opy, rk;
			cin >> s >> t >> opx >> opy >> rk;
			vector<int> l, r;
			l.clear(); r.clear();
			
			if(opx == 0) l.push_back(s);
			else {
				l.push_back(s);
				if(s != t){
					l.push_back(t);
					if(s != ju && t != ju) l.push_back(ju);
				}
			}
			
			if(opy == 0) r.push_back(t);
			else {
				r.push_back(s);
				if(s != t){
					r.push_back(t);
					if(s != ju && t != ju) r.push_back(ju);
				}
			}
			
			int sum = 0;
			for(auto it : l){
				for(auto IT : r){
					sum += check(it, IT, rk);
				}
			}
			
			cout << sum << "\n";
		}
		exit(0);
	}
}
namespace Subtask2{
	int maxn[100005], val[100005], cnt;
	
	void dfs(int x, int par){
		maxn[x] = x;
		val[x] = 0;
		for(auto it : g[x]){
			if(it == par) continue;
			dfs(it, x);
			val[x] = max(val[x], maxn[it]);
			maxn[x] = max(maxn[x], maxn[it]);
		}
	} 
	
	bool DFS(int x, int t, int par){
//		cout << "??? " << x << " " << t << " " << par << "\n";
		if(x == t) {
			return 1;
		}
		
		bool flag = 0;
		for(auto it : g[x]){
			if(it == par) continue;
			flag |= DFS(it, t, x);
		}
		cnt += (val[x] > val[t] || flag);
		
//		if(val[x] > val[t] || flag) cout << "!!! " << x << "\n";
		
		return flag;
	}
	void solve(){
		for(int i = 1; i < n; i++) {
			int x, y;
			cin >> x >> y;
			g[x].push_back(y);
			g[y].push_back(x);
		}
		cin >> q;
		while(q--) {
			int s, t, opx, opy, rk;
			cin >> s >> t >> opx >> opy >> rk;
			
			cnt = 1;
			dfs(s, 0);
			DFS(s, t, 0);
//			cout << cnt << " ";
			cout << (cnt <= rk ? 1 : 0) << "\n";
		}
	}
}
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> c >> n;
	if(c == 1) Subtask1::solve();
	else if(5 <= c && c <= 8) Subtask2::solve();
	return 0;
}
