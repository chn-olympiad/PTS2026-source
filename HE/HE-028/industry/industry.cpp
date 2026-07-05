#include<bits/stdc++.h>
#define Vec vector<int>
#define P push_back
#define Ch(le , re) (cid >= le && cid <= re)
using namespace std;

const int M = 100100 , N = 2010;
int cid , n , m , s , t , ox , oy , R , rt;
Vec to[M];

int dfn[M] , dep[M] , fa[M] , rnk[M] , siz[M] , son[M] , top[M] , dc;
void dfs1(int u){
	siz[u] = 1;
	for(int v : to[u]) if(v != fa[u]){
		fa[v] = u , dep[v] = dep[u] + 1 , dfs1(v) , siz[u] += siz[v];
		if(siz[v] > siz[son[u]]) son[u] = v;
	}
}
void dfs2(int u , int tp){
	dfn[u] = ++dc , rnk[dc] = u , top[u] = tp;
	if(son[u]) dfs2(son[u] , tp);
	for(int v : to[u]) if(v != fa[u] && v != son[u]) dfs2(v , v);
}
int lca(int u , int v){
	while(top[u] != top[v]){
		if(dep[top[u]] < dep[top[v]]) swap(u , v);
		u = fa[top[u]];
	}
	return dfn[u] < dfn[v] ? u : v;
}
int dis(int u , int v){ return dep[u] + dep[v] - 2 * dep[lca(u , v)] + 1; }
Vec pth(int u , int v){
	Vec res;
	int l = lca(u , v);
	while(u != l) res.P(u) , u = fa[u];
	while(v != l) res.P(v) , v = fa[v];
	res.P(l);
	return res;
}

int q1(int x , int y){ return x == y ? 1 : (x == rt || y == rt ? 2 : 3); }
bool c1(int x , int y , int r){ return q1(x , y) <= r; }
int sol1(){
	auto v1 = pth(s , ox ? t : s) , v2 = pth(oy ? s : t , t);
	int r = 0;
	for(int x : v1) for(int y : v2) r += c1(x , y , R);
	return r;
}
int sol2(){
	if(ox && oy) return dis(s , t);
	if(ox || oy) return 1;
	return s == t;
}
int rk[N][N];
string str[N][N] , as , str_[M];
void dfs3(int u , int f , int rt){
	vector<int> id;
	for(int v : to[u]) if(v != f) dfs3(v , u , rt) , id.P(v);
	sort(id.begin() , id.end() , [&](int x , int y){ return str[rt][x] > str[rt][y]; });
	str[rt][u] += ')';
	for(int v : id) str[rt][u] += str[rt][v];
	str[rt][u] += '(';
}
void dfs3_(int u , int f){
	vector<int> id;
	for(int v : to[u]) if(v != f) dfs3_(v , u) , id.P(v);
	sort(id.begin() , id.end() , [&](int x , int y){ return str_[x] > str_[y]; });
	str_[u] += ')';
	for(int v : id) str_[u] += str_[v];
	str_[u] += '(';
}
queue<int> q;
int vis[M] , d[M] , pre[M] , p1 , p2 , rad , st[M] , a0[M];
void dfs4(int u){
	for(int v : to[u]) if(v != fa[u]) dfs4(v) , st[u] = max(st[u] , st[v]);
	++st[u];
}
Vec rta;
set<int> St;
void pre34(){
	q.push(1);
	while(!q.empty()){
		int u = q.front(); q.pop() , vis[u] = 1 , p1 = u;
		for(int v : to[u]) if(!vis[v]) vis[v] = 1 , d[v] = d[u] + 1 , q.push(v);
	}
	memset(vis , 0 , sizeof(vis));
	q.push(p1) , d[p1] = 0;
	while(!q.empty()){
		int u = q.front(); q.pop() , vis[u] = 1 , p2 = u;
		for(int v : to[u]) if(!vis[v]) vis[v] = 1 , d[v] = d[u] + 1 , q.push(v) , pre[v] = u;
	}
	rad = d[p2] >> 1;
	if(!(d[p2] & 1)){
		rt = p2;
		while(d[rt] != rad) rt = pre[rt];
	}
	dfs4(1);
	for(int u = 1; u <= n; ++u){
		for(int v : to[u]) if(v != fa[u] && st[v] > rad) a0[u] = v;
		if(!a0[u]) a0[u] = fa[u];
	}
	if(!(d[p2] & 1)){
		dfs3_(rt , 0);
		for(int v : to[rt]){
			if(str_[v] > as) as = str_[v] , rta.clear() , rta.P(v);
			else if(str_[v] == as) rta.P(v);
		}
		for(int x : rta) St.insert(x);
	}
}
int sol34(){
	if(s == rt) return St.count(t);
	else return t == a0[s];
}
void pre58(){
	for(int i = 1; i <= n; ++i){
		dfs3(i , 0 , i);
		for(int j = 1; j <= n; ++j){
			rk[i][j] = 1;
			for(int k = 1; k <= n; ++k) rk[i][j] += j != k && str[i][k] > str[i][j];
		}
	}
}
int sol58(){ return rk[s][t] <= R; }

signed main(){
	freopen("industry.in" , "r" , stdin) , freopen("industry.out" , "w" , stdout);
	ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);

	cin>>cid>>n;
	for(int i = 1 , u , v; i < n; ++i) cin>>u>>v , to[u].P(v) , to[v].P(u);
	dfs1(1) , dfs2(1 , 1);

	if(Ch(1 , 1)) for(int i = 1; i <= n; ++i) if((int)to[i].size() == n - 1) rt = i;
	if(Ch(3 , 4)) pre34();
	if(Ch(5 , 8)) pre58();
	cin>>m;
	while(m--){
		cin>>s>>t>>ox>>oy>>R;
		if(Ch(1 , 1)) cout<<sol1()<<'\n';
		else if(Ch(2 , 2)) cout<<sol2()<<'\n';
		else if(Ch(3 , 4)) cout<<sol34()<<'\n';
		else if(Ch(5 , 8)) cout<<sol58()<<'\n';
	}

	return 0;
}