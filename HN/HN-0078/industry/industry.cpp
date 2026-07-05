#include <bits/stdc++.h>
using namespace std; 
#define fer(i, a, b, args...) for(int i = (a), ##args; i <= (b); i++)
#define fel(i, a, b, args...) for(int i = (a), ##args; i >= (b); i--)
#define fcr(i, a, b, args...) for(int i = (a), ##args; i < (b); i++)
#define fcl(i, a, b, args...) for(int i = int(a) - 1, ##args; i >= (b); i--)
template <typename T> void chmax(T &x, T y) { if(y > x) x = y; }
template <typename T> void chmin(T &x, T y) { if(y < x) x = y; }
using LL = long long; 
constexpr int N = 2e5 + 10; 
#define fi first
#define se second
#define epbk push_back
int n, q; 
vector <int> lbG[N]; 
namespace SUBTASK2 {
	int dep[N]; 
	int dfn[N], dfncnt; 
	int st[20][N]; 
	void dfs(int x, int fa) {
		st[0][dfn[x] = ++dfncnt] = fa; 
		dep[x] = dep[fa] + 1; 
		for(int const &to : lbG[x]) {
			if(to == fa) continue; 
			dfs(to, x); 
		}
	}
	int get_min(int x, int y) { return dfn[x] < dfn[y] ? x : y; }
	int lca(int x, int y) {
		if(x == y) return x; 
		if((x = dfn[x]) > (y = dfn[y])) swap(x, y); 
		int k = __lg(y - x++); 
		return get_min(st[k][x], st[k][y - (1 << k) + 1]); 
	}
	int get_dis(int x, int y) {
		return dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1; 
	}
	void work() {
		cin >> n; 
		fcr(i, 1, n, x, y) {
			cin >> x >> y; 
			lbG[x].epbk(y); 
			lbG[y].epbk(x); 
		}
		dfs(1, 0); 
		for(int j = 1; (1 << j) <= n; j++) {
			for(int i = 1; i + (1 << j) - 1 <= n; i++) {
				st[j][i] = get_min(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]); 
			}
		}
		cin >> q; 
		int s, t, ox, oy, r; 
		while(q--) {
			cin >> s >> t >> ox >> oy >> r; 
			if(!ox && !oy) cout << (s == t) << endl; 
			else if(!ox || !oy) cout << 1 << endl; 
			else cout << get_dis(s, t) << endl; 
		}
	}
}
namespace SUBTASK1 {
	int du[N]; 
	int rt; 
	int calc(int s, int t, int r) {
		if(s == rt) {
			if(t == rt) return 1; 
			else return r >= 2; 
		} else {
			if(s == t) return 1; 
			else if(t == rt) return r >= 2; 
			else return r >= 3; 
		}
	}
	void work() {
		cin >> n; 
		fcr(i, 1, n, x, y) {
			cin >> x >> y; 
			du[x]++; 
			du[y]++; 
		}
		fer(i, 1, n) {
			if(du[i] == n - 1) {
				rt = i; 
			}
		}
		cin >> q; 
		int s, t, ox, oy, r; 
		while(q--) {
			cin >> s >> t >> ox >> oy >> r; 
			vector <int> a, b; 
			a.epbk(s); b.epbk(t); 
			if(ox) {
				if(s != t) a.epbk(t); 
				if(s != rt && t != rt) a.epbk(rt); 
			}
			if(oy){
				if(s != t) b.epbk(s); 
				if(s != rt && t != rt) b.epbk(rt); 
			}
			int ans = 0; 
			for(int s : a) {
				for(int t : b) {
					ans += calc(s, t, r); 
				}
			}
			cout << ans << endl; 
		}
	}
}
namespace SUBTASK4 {
	int mxdep[N]; 
	vector <int> gd[N]; 
	int pre[N]; 
	void dfs(int x, int fa) {
		// dep[x] = dep[fa] + 1;
		mxdep[x] = 1;  
		pre[x] = fa; 
		for(auto const &to : lbG[x]) {
			if(to == fa) continue; 
			dfs(to, x); 
			chmax(mxdep[x], mxdep[to] + 1); 
		}
		gd[mxdep[x]].epbk(x); 
	}
	int rk[2005][2005]; 
	vector <int> f[2005]; 
	bool cmp(int x, int y) {
		// return f[x] < f[y]; 
		int n = f[x].size(), m = f[y].size(); 
		fer(i, 0, min(n, m) - 1) {
			if(f[x][i] < f[y][i]) return 1; 
			if(f[x][i] > f[y][i]) return 0; 
		}
		return n > m; 
	}
	void work() {
		cin >> n; 
		fcr(i, 1, n, x, y) {
			cin >> x >> y; 
			lbG[x].epbk(y); 
			lbG[y].epbk(x); 
		}
		fer(rt, 1, n) {
			fer(i, 1, n) {
				vector<int>().swap(gd[i]); 
				vector<int>().swap(f[i]); 
			}
			dfs(rt, 0);
			int cnt = 0; 
			fer(d, 1, n) {
				cnt += gd[d].size(); 
				for(int const &x : gd[d]) {
					for(int const &son : lbG[x]) {
						if(son == pre[x]) continue; 
						if(f[son].size() > f[x].size()) swap(f[son], f[x]); 
						for(int const &t : f[son]) f[x].epbk(t); 
						f[son].clear(); 
						f[x].epbk(rk[rt][son]); 
					}
					sort(f[x].begin(), f[x].end()); 
				}
				sort(gd[d].begin(), gd[d].end(), cmp); 
				int p = 1; 
				fcr(i, 0, gd[d].size()) {
					if(i > 0 && cmp(gd[d][i - 1], gd[d][i])) ++p; 
					rk[rt][gd[d][i]] = n - cnt + p; 
				}
			}
		}
		cin >> q; 
		int s, t, ox, oy, r; 
		while(q--) {
			cin >> s >> t >> ox >> oy >> r; 
			cout << (rk[s][t] <= r) << endl; 
		}
	}
}
signed main() {
	// freopen("industry12.in", "r", stdin); 
	freopen("industry.in", "r", stdin); 
	freopen("industry.out", "w", stdout); 
	ios::sync_with_stdio(0); 
	cin.tie(0); cout.tie(0); 
	int taskid; 
	cin >> taskid; 
	if(taskid == 1) SUBTASK1::work(); 
	if(taskid == 2) SUBTASK2::work(); 
	if(taskid >= 5 && taskid <= 8) SUBTASK4::work(); 


	return 0; 
}