#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 1e5 + 10;
int ID, n, Q, rt, Fa[N], dep[N], f[20][N];
bool le[N];
vector<int> ed[N];

struct node{
	vector<int> p;
	friend node operator + (node x, node y){
		node q;
		for(auto t : x.p) q.p.push_back(t);
		for(auto t : y.p) q.p.push_back(t);
		return q;
	}
	void clear(){
		p.clear();
		return;
	}
}a[N];

int comp(int x, int y){
	if(le[x] && le[y]) return 0;
	if(!le[x] && le[y]) return 1;
	if(le[x] && !le[y]) return 2;
	int len = min(a[x].p.size(), a[y].p.size());
	for(int i = 0; i < len; ++i){
		if(comp(a[x].p[i], a[y].p[i]) == 1) return 1;
		else if(comp(a[x].p[i], a[y].p[i]) == 2) return 2;
	}
	if(a[x].p.size() > a[y].p.size()) return 1;
	if(a[x].p.size() < a[y].p.size()) return 2;
	return 0;
}

bool cmp(int x, int y){
	return comp(x, y) == 1;
}

int calc(int x, int y, int r){
	if(x == rt){
		if(y == rt) return 1;
		return r >= 2 ? 1 : 0;
	}
	if(y == x) return 1;
	if(y == rt) return r >= 2 ? 1 : 0;
	return r >= 3 ? 1 : 0;
	return 0;
}

void dfs(int x, int fa){
	f[0][x] = Fa[x] = fa, le[x] = false, dep[x] = dep[fa] + 1, a[x].clear();
	if(ed[x].size() == 1 && fa) return le[x] = true, void();
	for(auto y : ed[x]){
		if(y == fa) continue;
		dfs(y, x), a[x].p.push_back(y);
	}
	sort(a[x].p.begin(), a[x].p.end(), cmp);
	return;
}

int lca(int x, int y){
	if(dep[x] < dep[y]) swap(x, y);
	int delta = dep[x] - dep[y];
	for(int i = 19; i >= 0; --i){
		if(delta < (1 << i)) continue;
		delta -= 1 << i, x = f[i][x];
	}
	if(x == y) return x;
	for(int i = 19; i >= 0; --i){
		if(f[i][x] == f[i][y]) continue;
		x = f[i][x], y = f[i][y];
	}
	return f[0][x];
}

inline int dis(int x, int y){
	return dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1;
}

void mian(){
	cin >> n;
	for(int i = 1, x, y; i < n; ++i)
		scanf("%d%d", &x, &y), ed[x].push_back(y), ed[y].push_back(x);
	if(ID == 1) for(int i = 1; i <= n; ++i) if(ed[i].size() == n - 1) rt = i;
	if(ID == 2) dfs(1, 0);
	for(int p = 1; p < 20; ++p)
		for(int i = 1; i <= n; ++i) f[p][i] = f[p - 1][f[p - 1][i]];
	cin >> Q;
	for(int s, t, ox, oy, r; Q; --Q){
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		int cnt = 0;
		if(ID == 1){
			int X[3] = {s, 0, 0}, Y[3] = {t, 0, 0};
			if(ox){
				if(s == rt){
					if(t == s) X[0] = s;
					else X[1] = t;
				}else{
					if(t == s) X[0] = s;
					else if(t == rt) X[1] = t;
					else X[1] = t, X[2] = rt;
				}
			}
			if(oy){
				if(t == rt){
					if(s == t) Y[0] = t;
					else Y[1] = s;
				}else{
					if(s == t) Y[0] = t;
					else if(s == rt) Y[1] = s;
					else Y[1] = s, Y[2] = rt;
				}
			}
			for(int i = 0; i < 3; ++i){
				if(!X[i]) continue;
				for(int j = 0; j < 3; ++j){
					if(!Y[j]) continue;
					cnt += calc(X[i], Y[j], r);
				}
			}
			printf("%d\n", cnt);
		}else if(ID == 2){
			if(ox && oy) printf("%d\n", dis(s, t));
			else if(!ox && !oy && s != t) puts("0");
			else puts("1");
		}else{
			dfs(s, 0);
			for(int i = 1; i <= n; ++i){
				if(i == t) continue;
				if(comp(t, i) == 2) ++cnt;
				if(cnt >= r) break;
			}
			if(cnt + 1 <= r) puts("1");
			else puts("0");
		}
	}
	return;
}

signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int T = 1;
	cin >> ID;
	for(; T; --T) mian();
	return 0;
}
