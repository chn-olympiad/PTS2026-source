#include <bits/stdc++.h>
using namespace std;
#define MAXN 100005
int C;
int n,q;
vector<int> g[MAXN];
void solve1(){
    int s,t,opx,opy,r;
    int rt;
    for (int i = 1;i <= n;i ++) if (g[i].size()>1) rt=i;
    while (q--){
        cin >>s>>t>>opx>>opy>>r;
        int ans=0;
        vector<int> rk;
        if (s==t) rk.emplace_back(1);
        else if (s==rt||t==rt){
            rk.emplace_back(2);
            if (opx==1) rk.emplace_back(1);
            if (opy==1) rk.emplace_back(1);
            if (opx==1&&opy==1) rk.emplace_back(2);
        }else{
            rk.emplace_back(3);
            if (opx==1){
                rk.emplace_back(2);
                rk.emplace_back(1);
            }
            if (opy==1){
                rk.emplace_back(2);
                rk.emplace_back(1);
            }
            if (opx==1&&opy==1){
                rk.emplace_back(1);
                rk.emplace_back(2);
                rk.emplace_back(2);
                rk.emplace_back(3);
            }
        }
        for (auto x:rk) if (x<=r) ans++;
        cout <<ans<<'\n';
    }
}
int f[MAXN][21];
int dep[MAXN];
void dfslca(int u,int fa){
	f[u][0]=fa;
	dep[u]=dep[fa]+1;
	for (int i = 1;i <= 20;i ++) f[u][i]=f[f[u][i-1]][i-1];
	for (int v:g[u]){
		if (v==fa) continue;
		dfslca(v,u);
	}
}
int LCA(int u,int v){
	if (dep[u]<dep[v]) swap(u,v);
	for (int i = 19;i >= 0;i --) if (dep[f[u][i]]>=dep[v]) u=f[u][i];
	if (u==v) return u;
	for (int i = 19;i >= 0;i --){
		if (f[u][i]!=f[v][i]){
			u=f[u][i];
			v=f[v][i];
		}	
	}
	return f[u][0];
}
void solve2(){
	dfslca(1,0);
	int s,t,opx,opy,r;
	while (q--){
		cin >>s>>t>>opx>>opy>>r;
		int ans=0;
		if (opx==0){
			if(opy==0) ans=(s==t);
			else ans=1; 
		}else{
			if (opy==0) ans=1;
			else{
				int lca=LCA(s,t); 
				ans=dep[s]+dep[t]-dep[lca]-dep[f[lca][0]];
			}
		}
		cout <<ans<<'\n';
	}
}
//💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩💩 U+1F92C U+1F92C U+1F92C U+1F92C U+1F92C U+1F92C U+1F92C U+1F92C U+1F4A9 U+1F4A9 U+1F4A9 U+1F4A9 U+1F4A9 U+1F4A9 U+1F4A9 U+1F4A9
int nowrt;
int mx[2005][2005];
void dfs(int u,int fa){
	for (int v:g[u]){
		if (v==fa) continue;	
		dfs(v,u);
		mx[nowrt][u]=max(mx[nowrt][u],mx[nowrt][v]+1);
	}
}
pair<int,int> a[MAXN];
int rk[2005][2005];
void solve8(){
	for (int i = 1;i <= n;i ++){
		nowrt=i;
		dfs(i,0);
//		for (int j = 1;j <= n;j ++) cout <<mx[i][j]<<' ';
//		cout <<'\n';
	}
//	cout <<'\n';
	for (int i = 1;i <= n;i ++){
		for (int j = 1;j <= n;j ++) a[j]=make_pair(-mx[i][j],j);
		sort(a+1,a+n+1);
//		reverse(a+1,a+n+1);
		for (int j = 1;j <= n;j ++) rk[i][a[j].second]=j; 
	}
//	for (int i = 1;i <= n;i ++){
//		for (int j = 1;j <= n;j ++) cout <<rk[i][j]<<' ';
//		cout <<'\n';	
//	}
	int s,t,opx,opy,r;
	while (q--){
		cin >>s>>t>>opx>>opy>>r;
		cout <<(rk[s][t]<=r)<<'\n';
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
//    freopen("industry11.in","r",stdin);
//    freopen("3.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >>C;
    cin >>n;
    for (int i = 1,u,v;i < n;i ++){
        cin >>u>>v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }
    cin >>q;
    if (C==1){
        solve1();
        return 0;
    }
    if (C==2){
    	solve2();	
    	return 0;
    }
    if (C<=8){
    	solve8();
		return 0;	
    }
//    	solve8();
    return 0;
}
