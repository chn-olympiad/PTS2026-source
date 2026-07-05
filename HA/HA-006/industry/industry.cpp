#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define uint unsigned long long
#define Air
inline int read(){
	int t = 0, f = 1; char ch = getchar();
	while(ch < '0' || ch > '9') {if(ch == '-') f = -f; ch = getchar();}
	while(ch >= '0' && ch <= '9'){t = t * 10 + ch - '0'; ch = getchar();}
	return t * f;
}
int TCS;
int n;
int q;
const int N = 1e5 + 10, P = 2003, MOD = 998244853, M = 2010;
vector<int>e[N];
namespace Sub2{
	int fa[N][21];
	int dep[N];
	void dfs(int now, int ff){
		fa[now][0] = ff;
		dep[now] = dep[ff] + 1;
		for(int i = 1; i <= 20; i++){
			fa[now][i] = fa[fa[now][i - 1]][i - 1];
		}
		for(auto y: e[now]){
			if(y == ff) continue;
			dfs(y, now);
		}
	}
	int LCA(int x, int y){
		if(dep[x] < dep[y]) swap(x, y);
		int tmp = dep[x] - dep[y];
		int now = 0;
		while(tmp) {
			if(tmp & 1){
				x = fa[x][now];
			}
			tmp >>= 1; now ++;
		} 
		if(x == y) return x;
		for(int i = 20; i >= 0; i--){
			if(fa[x][i] != fa[y][i]){
				x = fa[x][i];
				y = fa[y][i];
			}
		}
		return fa[x][0];
	}
	int dis(int x, int y){
		int z = LCA(x, y);
		return dep[x] + dep[y] - (dep[z] * 2) + 1;
	}
	void solve(){
		dfs(1, 0);
		q = read();
		while(q--){
			int s = read(), t = read();
			int op1 = read(), op2 = read();
			int r = read();
			if(op1 && op2){
				cout << dis(s, t) << '\n';
			}
			else{
				if(op1 || op2){
					cout << 1 << '\n';
				}
				else{
					cout << 0 << '\n';
				}
			}
		}
	}
}
namespace Sub1{
	int rt;
	vector<int> q1, q2;
	int ask(int x, int y){
		if(x == rt){
			if(y == rt) return 1;
			return 2;
		}
		else{
			if(y == x) return 1;
			if(y == rt) return 2;
			return 3;
		}
	}
	void solve(){
		for(int i = 1; i <= n; i++){
			if(e[i].size() == n - 1){
				rt = i;
				break;
			}
		}
		q = read();
		while(q--){
			q1.clear(); q2.clear();
			int s = read(), t = read();
			int op1 = read(), op2 = read();
			int r = read();
			if(op1){
				if(s == t){
					q1.push_back(s);
				}
				else{
					if(s == rt || t == rt){
						q1.push_back(s);
						q1.push_back(t);
					}
					else{
						q1.push_back(s);
						q1.push_back(t);
						q1.push_back(rt);
					}
				}
			}
			else q1.push_back(s);
			if(op2){
				if(s == t){
					q2.push_back(s);
				}
				else{
					if(s == rt || t == rt){
						q2.push_back(s);
						q2.push_back(t);
					}
					else{
						q2.push_back(s);
						q2.push_back(t);
						q2.push_back(rt);
					}
				}
			}
			else q2.push_back(t);
			int cnt = 0;
			for(auto x: q1){
				for(auto y: q2){
					cnt += (ask(x, y) <= r);
				}
			}
			cout << cnt << '\n';
		}
	}
}
struct Data{
	int x, y, id;
};

namespace Sub3{
	int rk[M];
	int ans[M];
	vector<Data> que[M];
	int hsh[M];
	int len[M];
	int pw[M];
	bool flag[M];
	int du[M];
	int cnt[N];
	bool cmp(int x, int y){
		int mln = min(len[x], len[y]);
		int v1 = hsh[x] / pw[len[x] - mln], v2 = hsh[y] / pw[len[y] - mln];
		return (v1 == v2) ? (v1 < v2) : (len[x] < len[y]);
	}	
	void topo(int rt){
		queue<int> q; while(q.size()) q.pop();
		rk[0] = 0;
		for(int i = 1; i <= n; i++){
			len[i] = 0;
			hsh[i] = 0;
			flag[i] = 0;
			du[i] = e[i].size();
			if(du[i] == 1 && i != rt){
				q.push(i);
				flag[i] = 1;
				len[i] = 1;
				rk[i] = 1;
				rk[0] ++;
			}
		}
		while(q.size()){
			vector<int> tmp; tmp.clear();
			tmp.push_back(q.front()); int nvl = rk[q.front()];
			q.pop();
			while(q.size() && rk[q.front()] == nvl){
				tmp.push_back(q.front());
				q.pop();
			}
			vector<int> trans; trans.clear();
			for(auto now: tmp){
				for(auto y: e[now]){
					if(flag[y]) continue;
					du[y] --;
					hsh[y] += pw[len[y]] * rk[now];
					len[y] ++;
					if(du[y] <= 1 && !flag[y]){
						flag[y] = 1;
						trans.push_back(y);
					}
				}
			}
			if(!trans.size()) return ;
			sort(trans.begin(), trans.end(), cmp);
			rk[trans[0]] = ++rk[0];
			q.push(trans[0]);
			for(int i = 1; i < trans.size(); i++){
				++rk[0];
				int y = trans[i], z = trans[i - 1];
				q.push(y);
				if(hsh[y] == hsh[z] && len[y] == len[z]){
					rk[y] = rk[z];
				}
				else rk[y] = rk[0];
			}
		}
	}
	void solve(){
		pw[0] = 1;
 		q = read();
		for(int i = 1; i <= n; i++){
			que[i].clear();
			pw[i] = pw[i - 1] * (n + 1);
		}
		for(int i = 1; i <= q; i++){
			int x = read(), y = read();
			read(); read(); int r = read();
			que[x].push_back({y, r, i});
		}
		for(int i = 1; i <= n; i++){
			topo(i);
			for(int j = 1; j <= n; j++){
				cnt[rk[j]] ++;
			}
			for(int j = n - 1; j >= 1; j--){
				cnt[j] += cnt[j + 1];
			}
			for(int j = 1; j <= n; j++){
				rk[j] = cnt[rk[j] + 1] + 1;
			}
			for(auto y: que[i]){
				ans[y.id] = (rk[y.x] <= y.y);
			}
			for(int j = 1; j <= n; j++){
				cnt[j] = 0;
			}
		}
		for(int i = 1; i <= q; i++){
			cout << ans[i] << '\n';
		}
	}
}
signed main(){
#ifdef Air
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
#endif
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	TCS = read();
	n = read();
	for(int i = 1; i < n; i++){
		int x = read(), y = read();
		e[x].push_back(y);
		e[y].push_back(x);
	}
	if(TCS == 1){
		Sub1::solve();
		return 0;
	}
	if(TCS == 2){
		Sub2::solve();
		return 0;
	}
	if(TCS >= 5 && TCS <= 6){
		Sub3::solve();
		return 0;
	}
	return 0;
}