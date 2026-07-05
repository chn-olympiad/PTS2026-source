#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned ll
#define db double
#define pir pair<int, int>
#define fs first
#define sc second
#define Ciallo true
#define MAXN 100010
#define N 2010

ll read(){
	ll f = 1, s = 0;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		s = s * 10 + c - '0';
		c = getchar();
	}
	return s * f;
}

namespace SP_A{
	int deg[MAXN],rot;
	int n,m;
	
	void work(){
		n = read();
		for(int i = 1;i < n; ++i){
			int x = read(), y = read();
			++ deg[x], ++ deg[y];		
		}
		
		for(int i = 1;i <= n; ++i){
			if(deg[i] == n - 1)rot = i;
		}
		
		m = read();
		for(int i = 1;i <= m; ++i){
			int ans = 0;
			int s = read(),t = read(), ox = read(), oy = read(), r = read();
			vector <int> X, Y;
			
			if(ox == 0 || s == t)X.push_back(s);
			else{
				if(t == rot || s == rot)X.push_back(s), X.push_back(t);
				else X.push_back(s), X.push_back(t), X.push_back(rot);
			}
			if(oy == 0 || s == t)Y.push_back(t);
			else{
				if(t == rot || s == rot)Y.push_back(s), Y.push_back(t);
				else Y.push_back(s), Y.push_back(t), Y.push_back(rot);
			}
			
			for(auto x : X){
				for(auto y : Y){
					int rk = 0;
					if(x == rot){
						if(y == rot)rk = 1;
						else rk = 2;
					}else{
						if(y == x)rk = 1;
						else if(y == rot)rk = 2;
						else rk = 3;
					}
					
					if(rk <= r)++ ans;
				}
			}
			
			cout << ans << endl;
		}
		
	}
}

namespace SP_Brle2{
	int n,m;
	int dep[MAXN],len[MAXN];
	int f[MAXN][2];
	vector <int> e[MAXN],son[MAXN];
	vector <ull> pre[MAXN];
	ull hs[MAXN];
	int tre[MAXN];
	int pfa[MAXN][22],dfn[MAXN],lst[MAXN],vdep,stp;
	
	int mx_dep, rot1;
	void dfs1(int x, int p, int dep_now){
		if(dep_now > mx_dep){
			mx_dep = dep_now, rot1 = x;
		}
		
		for(auto y : e[x]){
			if(y == p)continue;
			dfs1(y, x, dep_now + 1);
		}
	}
	
	int fa[MAXN];
	int rot2;
	void dfs2(int x, int dep_now){
		dep[x] = dep_now;
		if(dep_now > mx_dep){
			mx_dep = dep_now;
			rot2 = x;
		}
		
		for(auto y : e[x]){
			if(y == fa[x])continue;
			fa[y] = x;
			dfs2(y, dep_now + 1);
		}
	}
	
	// return tree if subtree x > subtree y 
	bool cmp(int x, int y){
//		cerr << "cmp : " << x << " " << y << " " << len[x] << " " << len[y] << endl;
		if(len[x] > len[y])return Ciallo;
		else if(len[x] < len[y])return false;
		if(hs[x] == hs[y])return false;
		
		int l = 0, r = min(son[x].size(), son[y].size()) - 1;
		if(pre[x][r] == pre[y][r])return son[x].size() > son[y].size();
		
		while(r > l){
			int mid = (l + r) >> 1;
			if(pre[x][mid] != pre[y][mid])r = mid;
			else l = mid + 1;
		}
		int px = son[x][l], py = son[y][l];
		return cmp(px, py);
	}
	
	void dfs3(int x, int p){
//		cout << "dfs3 : " << x << " " << p << " " << e[x].size() << endl;
		hs[x] = 1;
		f[x][1] = p;
		fa[x] = p, dep[x] = dep[p] + 1;
//		if(dep[x] == vdep)tre[x] ++;
		dfn[x] = ++ stp;
		pfa[x][0] = p;
		for(int i = 1;i <= 20; ++i)pfa[x][i] = pfa[pfa[x][i - 1]][i - 1];
		
		for(auto y : e[x]){
			if(y == p)continue;
			dfs3(y, x);
//			if(tre[y])tre[x] = 1;
			son[x].push_back(y);
			hs[x] *= y;
			len[x] = max(len[x], len[y] + 1);
		}
		hs[x] += 131;
		
		pre[x].resize(son[x].size());
		if(son[x].size()){
			sort(son[x].begin(), son[x].end(), cmp);
//			cerr << "done sort : " << x << endl;
			pre[x][0] = hs[son[x][0]];
			for(int i = 1;i < son[x].size(); ++i){
				pre[x][i] = pre[x][i - 1] * hs[son[x][1]];
			}
		}
		
		lst[x] = stp;
	}

	int hrot0, hrot1;
	void getrot1(int x, int to_dep){
//		cout << x << " " << to_dep << " " << dep[x] << endl;
		if(dep[x] == to_dep){
			hrot0 = x;
			return;
		}else getrot1(fa[x], to_dep);
	}
	void getrot2(int x, int to_dep){
		if(dep[x] == to_dep){
			hrot1 = x;
			return;
		}else getrot2(fa[x], to_dep);
	}
	
	int lca(int x, int y){
		if(dep[x] < dep[y])swap(x, y);
		for(int i = 20;i >= 0; --i){
			if(dep[pfa[x][i]] >= dep[y])x = pfa[x][i];
		}
		if(x == y)return x;
		for(int i = 20;i >= 0; --i){
			if(pfa[x][i] != pfa[y][i]){
				x = pfa[x][i];
				y = pfa[y][i];
			}
		}
		return pfa[x][0];
	}
	
//	void makech(vector <int>& ch, int s, int t){
//		if(dep[s] < dep[t])swap(s, t);
//		while(dep[s] > dep[t]){
//			ch.push_back(s);
//			s = fa[s];
//		}
//		
//		while(s != t){
//			ch.push_back(s);
//			ch.push_back(t);
//			s = fa[s], t = fa[t];
//		}
//		
//		ch.push_back(s);
//		cerr << ch.size() << endl;
//	}

	bool ins(int x, int y){
		return dfn[y] >= dfn[x] && dfn[y] <= lst[x];
	}
	
	void work(){
		n = read();
		for(int i = 1;i <= n; ++i)f[i][0] = i;
		for(int i = 1;i < n; ++i){
			int x = read(),y = read();
			e[x].push_back(y), e[y].push_back(x);
		}
		
		mx_dep = 0;
		dfs1(1, 0, 1);
//		cerr << "done dfs1 \n";
		mx_dep = 0;
		dfs2(rot1, 1);
//		cerr << "done dfs2 \n";
//		cerr << mx_dep << " " << rot2 << endl;
		
		bool flag = (mx_dep & 1);
		if(flag){
			getrot1(rot2, mx_dep / 2 + 1);
			cerr << hrot0 << endl;
			dfs3(hrot0, 0);
//			cerr << "done dfs3\n";
			f[hrot0][1] = son[hrot0][0];
			
		}else{
			getrot1(rot2, mx_dep / 2);
			getrot2(rot2, mx_dep / 2 + 1);
			dfs3(hrot0, hrot1);
			dep[hrot0] = 0;
			dfs3(hrot1, hrot0);
			dep[hrot0] = 1;
		}
		
		m = read();
		for(int i = 1;i <= m; ++i){
			int s = read(),t = read(),ox = read(), oy = read(), r = read();
			int ans = 0;
			
			if(s == t){
				cout << 1 << endl;
				continue;
			}

			if(ox == 0 && oy == 0){
				if(r == 1 && f[s][0] == t)++ ans;
				else if(r == 2 && (f[s][0] == t || f[s][1] == t))++ ans;
			}else if(ox == 0 || oy == 0){
				++ ans;
				if(r == 2){
					if(!flag){
						if((ins(hrot1, s) && ins(hrot0, t)) || (ins(hrot1, t) && ins(hrot0, s)))++ ans;
						else{
							int lc = lca(s, t);
							if(ox == 0 && lc != s)++ ans;
							else if(oy == 0 && lc == t) ++ ans;
						}
					}else{
						if(ox == 0 && s == hrot0){
							if(ins(f[hrot0][1], t))++ ans;
						}else if(oy == 0 && t == f[hrot0][1]){
							if(!ins(f[hrot0][1], s))++ ans;
						}else{
							int lc = lca(s, t);
							if(ox == 0 && lc != s)++ ans;
							else if(oy == 0 && lc == t) ++ ans;
						}
					}
				}
			}else{
				if(!flag){
					if((ins(hrot1, s) && ins(hrot0, t)) || (ins(hrot1, t) && ins(hrot0, s))){
						if(r == 1)ans = dep[s] + dep[t];
						else ans = (dep[s] + dep[t]) * 2;
					}else{
						int lc = lca(s, t);
						ans = dep[s] + dep[t] - dep[lc];
						if(lc != hrot0 && lc != hrot1)ans -= dep[fa[lc]];
						if(r == 2)ans += dep[s] + dep[t] - 2 * dep[lc];
					}
				}else{
					int lc = lca(s, t);
					ans += dep[s] + dep[t] - dep[lc] - dep[fa[lc]];
					if(r == 2){
						ans += dep[s] + dep[t] - 2 * dep[lc];
						if(lc == hrot0 && (ins(f[hrot0][1], s) || ins(f[hrot0][1], t))) ++ ans;
					}

				}
			}
			
			cout << ans << endl;
		}
		
	}
}

namespace SP_Bnle2000{
	
	int rk[N][N],fa[N][N],len[N][N];
	vector <int> e[N],son[N][N];
	vector <ull> pre[N][N];
	ull hs[N][N];
	int n,m;
	
	bool cmp(int x, int y, int rot){
		if(hs[rot][x] == hs[rot][y])return false;
		if(len[rot][x] > len[rot][y])return Ciallo;
		else if(len[rot][x] < len[rot][y])return false;
		
		int l = 0, r = min(son[rot][x].size(), son[rot][y].size()) - 1;
		if(pre[rot][x][r] == pre[rot][y][r])return son[rot][x].size() > son[rot][y].size();
		while(r > l){
			int mid = (l + r) >> 1;
			if(pre[rot][x][mid] != pre[rot][y][mid])r = mid;
			else l = mid + 1;
		}
		int px = son[rot][x][l], py = son[rot][y][l];
		return cmp(px, py, rot);
	}
//	
//	bool cmp(int x, int y){
////		cerr << "cmp : " << x << " " << y << " " << len[x] << " " << len[y] << endl;
//		if(len[x] > len[y])return Ciallo;
//		else if(len[x] < len[y])return false;
//		if(hs[x] == hs[y])return false;
//		
//		int l = 0, r = min(son[x].size(), son[y].size()) - 1;
//		if(pre[x][r] == pre[y][r])return son[x].size() > son[y].size();
//		
//		while(r > l){
//			int mid = (l + r) >> 1;
//			if(pre[x][mid] != pre[y][mid])r = mid;
//			else l = mid + 1;
//		}
//		int px = son[x][l], py = son[y][l];
//		return cmp(px, py);
//	}
	
	void dfs(int x, int p, int rot){
		hs[rot][x] = 1;
		fa[rot][x] = p;
		for(auto y : e[x]){
			if(y == p)continue;
			dfs(y, x, rot);
			len[rot][x] = max(len[rot][x], len[rot][y] + 1);
			hs[rot][x] *= hs[rot][y];
			son[rot][x].push_back(y);
		}
		hs[rot][x] += 13331;
	
		pre[rot][x].resize(son[rot][x].size());	
	
		if(son[rot][x].size()){
			auto ccmp = [&](int a, int b){
				return cmp(a, b, rot);
			};
			sort(son[rot][x].begin(), son[rot][x].end(), ccmp);
			
			pre[rot][x][0] = hs[rot][son[rot][x][0]];
			for(int i = 1;i < son[rot][x].size(); ++i){
				pre[rot][x][i] = pre[rot][x][i - 1] * hs[rot][son[rot][x][i]];
			}
		}
	}
	
//		void dfs3(int x, int p){
////		cout << "dfs3 : " << x << " " << p << " " << e[x].size() << endl;
//		hs[x] = 1;
//		f[x][1] = p;
//		fa[x] = p, dep[x] = dep[p] + 1;
////		if(dep[x] == vdep)tre[x] ++;
//		dfn[x] = ++ stp;
//		pfa[x][0] = p;
//		for(int i = 1;i <= 20; ++i)pfa[x][i] = pfa[pfa[x][i - 1]][i - 1];
//		
//		for(auto y : e[x]){
//			if(y == p)continue;
//			dfs3(y, x);
////			if(tre[y])tre[x] = 1;
//			son[x].push_back(y);
//			hs[x] *= y;
//			len[x] = max(len[x], len[y] + 1);
//		}
//		hs[x] += 131;
//		
//		pre[x].resize(son[x].size());
//		if(son[x].size()){
//			sort(son[x].begin(), son[x].end(), cmp);
////			cerr << "done sort : " << x << endl;
//			pre[x][0] = hs[son[x][0]];
//			for(int i = 1;i < son[x].size(); ++i){
//				pre[x][i] = pre[x][i - 1] * hs[son[x][1]];
//			}
//		}
//		
//		lst[x] = stp;
//	}
	
	void work(){
		n = read();
		for(int i = 1;i < n; ++i){
			int x = read(),y = read();
			e[x].push_back(y);
			e[y].push_back(x);
		}
		
		for(int rot = 1; rot <= n; ++rot){
			vector <int> vec;
			for(int i = 1;i <= n; ++i)vec.push_back(i);
			dfs(rot, 0, rot);
			auto ccmp = [&](int a, int b){
				return cmp(a, b, rot);
			};
			sort(vec.begin(), vec.end(), ccmp);
			rk[rot][vec[0]] = 1;
			assert(vec[0] == rot);
			for(int i = 1;i < n; ++ i){
				if(hs[rot][vec[i]] == hs[rot][vec[i - 1]])rk[rot][vec[i]] = rk[rot][vec[i - 1]];
				else rk[rot][vec[i]] = rk[rot][vec[i - 1]] + 1;
			}
		}
		
		for(int i = 1;i <= n; ++i){
			for(int j = 1;j <= n; ++j){
				cerr << rk[i][j] << " ";
			}
			cerr << endl;
		}
		
		m = read();
		for(int i = 1;i <= m; ++i){
			int s = read(),t = read(),ox = read(),oy = read(),r = read();
//			cout << i << " " << rk[s][t] << endl;
			if(rk[s][t] <= r)cout << 1 << endl;
			else cout << 0 << endl;
		}
	}
}

int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	int c = read();
	if(c == 1){
		SP_A::work();
	}else if(c == 2 || c == 3 || c == 4){
		SP_Brle2::work();
	}else if(c >= 5 && c <= 8){
		SP_Bnle2000::work();
	}else{
		cout << "I can't solve it\n";
	}

	return 0;
}

