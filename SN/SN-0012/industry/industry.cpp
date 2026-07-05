#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef long long ll;
#define L(i,j,k) for(int i = (j);i <= (k);++i)
#define R(i,j,k) for(int i = (j);i >= (k);--i)
const int T = 3e3+10;
int op;
int n,m;
struct eee {
	int v,nex;
}e[T<<1];
int head[T],cn = 0;
void add(int u,int v) {
	cn++;
	e[cn].v = v,e[cn].nex = head[u];
	head[u] = cn;
}
int dep[T],fa[T];
void dfs(int u,int f) {
	fa[u] = f;
	dep[u] = 1;
	for(int i = head[u],v;i;i = e[i].nex) {
		v = e[i].v;
		if(v == f) continue;
		dfs(v,u);
		dep[u] = max(dep[u],dep[v]+1);
	}
}
int lcnt[T];
vector<int>vec[T];
int h;
void get(int u,int f) {
	for(int i = head[u],v;i;i = e[i].nex) {
		v = e[i].v;
		if(v == f) continue;
		get(v,u);
		vec[h].push_back(dep[v]);
	}
}
bool cmp(int a,int b) {
	return a > b;
}
bool check(int x,int y) {
	h = x,get(x,fa[x]);
	sort(vec[x].begin(),vec[x].end(),cmp);
	int lx = vec[x].size(),ly = vec[y].size();
	L(i,0,min(lx,ly)-1) {
		if(vec[x][i] != vec[y][i]) {
			if(vec[x][i] > vec[y][i]) return true;
			return false;
		}
	}
	if(vec[x].size() > vec[y].size()) return true;
	return false;
}

void solve() {
	cin >> n;
	int u,v;
	L(i,1,n-1) {
		cin >> u >> v;
		add(u,v),add(v,u);
	}
	cin >> m;
	int x,y,o1,o2,r;
	while(m--) {
		cin >> x >> y >> o1 >> o2 >> r;
		dfs(x,0);
		L(i,0,n+2) lcnt[i] = 0;
		L(i,1,n) vec[i].clear();
		L(i,1,n) lcnt[dep[i]]++;
		int zans = 1;
		L(i,dep[y]+1,n) zans += lcnt[i];
		h = y;
		get(y,fa[y]);
		sort(vec[y].begin(),vec[y].end(),cmp);
		L(i,1,n) {
			if(i != y && dep[i] == dep[y])
				if(check(i,y) == true)//i > y
					zans++;
		}
		if(zans <= r) cout << 1 << '\n';
		else cout << 0 << '\n';
	}
}
signed main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0);
	int t = 1;cin >> op;while(t--)
	solve();
	return 0;
}

