#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
const int N = 2e5 + 5,M = 105;
int c,n,u,v,rk[M][M],dis[M][M],CMP[M][M][M],p[N],m,s,t,ox,oy,r,rt,dep[N],f[N][21];
vector<int> g[N];
void dfs(int rt,int u,int fa){
	for(auto v : g[u]){
		if(v == fa)continue;
		dis[rt][v] = dis[rt][u] + 1;
		dfs(rt,v,u);
	}
}
bool cmp(int u,int x,int y){
	if(~CMP[u][x][y])return CMP[u][x][y];
	vector<int> vx,vy;
	for(auto v : g[x]){
		if(dis[v][u] > dis[x][u])vx.push_back(v);
	}
	sort(vx.begin(),vx.end(),[&](int x,int y){return cmp(u,y,x);});
	for(auto v : g[y]){
		if(dis[v][u] > dis[y][u])vy.push_back(v);
	}
	sort(vy.begin(),vy.end(),[&](int x,int y){return cmp(u,y,x);});
	for(int i = 0;i < vx.size() && i < vy.size();i++){
		bool flg1 = cmp(u,vx[i],vy[i]),flg2 = cmp(u,vy[i],vx[i]);
		if(flg1 || flg2)return CMP[u][x][y] = flg1;
	}
	return CMP[u][x][y] = (vx.size() < vy.size());
}
int calc(int x,int y){
	if(x == rt)return (y == rt ? 1 : 2);
	else if(x == y)return 1;
	else return (y == rt ? 2 : 3);
}
void solve2(){
	for(int i = 1;i <= n;i++){
		if(g[i].size() ^ 1)rt = i;
	}
	cin >> m;
	while(m--){
		cin >> s >> t >> ox >> oy >> r;
		vector<int> vx,vy;
		if(!ox)vx.push_back(s);
		else{
			if(s == t)vx.push_back(s);
			else{
				vx.push_back(s),vx.push_back(t);
				if(s != rt && t != rt)vx.push_back(rt);
			}
		}
		if(!oy)vy.push_back(t);
		else{
			if(s == t)vy.push_back(s);
			else{
				vy.push_back(s),vy.push_back(t);
				if(s != rt && t != rt)vy.push_back(rt);
			}
		}
		int ans = 0;
		for(auto i : vx){
			for(auto j : vy)ans += (calc(i,j) <= r);
		}
		cout << ans << endl;
	}
}
void dfs2(int u,int fa){
	f[u][0] = fa,dep[u] = dep[fa] + 1;
	for(int i = 1;i <= 20;i++)f[u][i] = f[f[u][i - 1]][i - 1];
	for(auto v : g[u]){
		if(v == fa)continue;
		dfs2(v,u);
	}
}
int LCA(int u,int v){
	if(dep[u] < dep[v])swap(u,v);
	for(int i = 20;i >= 0;i--){
		if(dep[f[u][i]] >= dep[v])u = f[u][i];
	}
	if(u == v)return u;
	for(int i = 20;i >= 0;i--){
		if(f[u][i] != f[v][i])u = f[u][i],v = f[v][i];
	}
	return f[u][0];
}
int gdis(int x,int y){
	return dep[x] + dep[y] - 2 * dep[LCA(x,y)] + 1;
}
void solve3(){
	dfs2(1,0);
	cin >> m;
	while(m--){
		cin >> s >> t >> ox >> oy >> r;
		if(ox && oy)cout << gdis(s,t) << endl;
		else if(!ox && !oy)cout << (s == t) << endl;
		else cout << "1\n";
	}
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> c >> n;
	for(int i = 1;i < n;i++){
		cin >> u >> v;
		g[u].push_back(v),g[v].push_back(u);
	}
	if(c == 1)solve2(),exit(0);
	if(c == 2)solve3(),exit(0);
	for(int i = 1;i <= n;i++)dfs(i,i,0);
	memset(CMP,-1,sizeof(CMP));
	for(int i = 1;i <= n;i++){
		for(int j = 1;j <= n;j++){
			rk[i][j] = 1;
			for(int k = 1;k <= n;k++)rk[i][j] += cmp(i,j,k); 
		}
	}
	cin >> m;
	while(m--){
		cin >> s >> t >> ox >> oy >> r;
		vector<int> vx,vy;
		if(!ox)vx.push_back(s);
		else{
			for(int i = 1;i <= n;i++){
				if(dis[i][s] + dis[i][t] == dis[s][t])vx.push_back(i);
			}
		}
		if(!oy)vy.push_back(t);
		else{
			for(int i = 1;i <= n;i++){
				if(dis[i][s] + dis[i][t] == dis[s][t])vy.push_back(i);
			}
		}
		int ans = 0;
		for(auto i : vx){
			for(auto j : vy)ans += (rk[i][j] <= r);
		}
		cout << ans << endl;
	}
}
