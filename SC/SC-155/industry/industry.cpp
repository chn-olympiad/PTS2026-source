#include<bits/stdc++.h>
#define N 2010
using namespace std;
int c,n,m,b,dd[201000],dep[201000],rk[N][N],val[201000],s[N][N],h[N][N],ch[N],ed[N],fr[201000];
vector<int> E[201000],son[N];
void getdep(int x,int fa){ dep[x]=1; son[fa].push_back(x);
	for(int y:E[x]) if(y!=fa) getdep(y,x),dep[x]=max(dep[x],dep[y]+1);
}
void dfstrie(int rt){
	if(ed[rt]){int x=b-ed[rt];ed[rt]=x+1,b=x;}
	sort(h[rt]+1,h[rt]+ch[rt]+1,greater<int>());
	for(int i=1;i<=ch[rt];i++) dfstrie(s[rt][h[rt][i]]);
}
void solverank(int rt){
	for(int i=1;i<=n;i++) son[i].clear();
	getdep(rt,0); vector<vector<int>> t(n+1);
	for(int i=1;i<=n;i++) t[dep[i]].push_back(i);
	b=n-t[1].size(); for(int x:t[1]) val[x]=b+1; 
	for(int i=2;i<=n;i++){
		for(int x:t[i]) sort(son[x].begin(),son[x].end(),[](int u,int v){return val[u]<val[v];});
		int cnt=1; for(int x:t[i]){
			int pos=1; for(int y:son[x]){ int w=val[y];
				if(!s[pos][w]) s[pos][w]=++cnt,h[pos][++ch[pos]]=w; pos=s[pos][w];
			} ++ed[pos],fr[x]=pos;
		} dfstrie(1);
		for(int x:t[i]) val[x]=ed[fr[x]];
		for(int i=1;i<=cnt;i++){for(int j=1;j<=ch[i];j++) s[i][h[i][j]]=0; ch[i]=ed[i]=0;}
	} for(int i=1;i<=n;i++) rk[rt][i]=val[i];
}
void dfs(int u,int fa){ fr[u]=fa,dep[u]=dep[fa]+1;
	for(int v:E[u]) if(v!=fa) dfs(v,u);
}
int getlen(int u,int v){
	if(dep[u]>dep[v]) swap(u,v);
	int uu=u; if(u==v) return 1;
	int x=1,ans; dd[u]=1; while(u!=0) u=fr[u],dd[u]=++x;
	x=0; while(v!=0){v=fr[v],++x; if(dd[v]){ans=x+dd[v]; break;}}
	dd[uu]=0; while(uu!=0) uu=fr[uu],dd[uu]=0;
	return ans;
}
int main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	cin>>c>>n; for(int i=1,u,v;i<n;i++) cin>>u>>v,E[u].push_back(v),E[v].push_back(u);
	if(c==2){ cin>>m;
		dfs(1,0); for(int i=1;i<=m;i++){ int x,y,ox,oy,r; cin>>x>>y>>ox>>oy>>r;
			if(ox==0&&oy==0&&x!=y) cout<<0<<endl;
			else cout<<(ox==0||oy==0?1:getlen(x,y))<<endl;
		}
	}else{
		for(int i=1;i<=n;i++) solverank(i);
		cin>>m; for(int i=1;i<=m;i++){int x,y,ox,oy,r; cin>>x>>y>>ox>>oy>>r; cout<<(rk[x][y]<=r)<<endl;}
	}
}