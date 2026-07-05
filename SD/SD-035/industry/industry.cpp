#include<bits/stdc++.h>
using namespace std;
#define PII pair<int,int>
#define F first
#define S second
const int N=1e5+5;
int d[N],up[N][20],f[N];
int c,n,m,mx[N],MX;
int X[N],Y[N];
vector<int>e[N];
vector<int>ans[N];
int C[N];
vector<PII>D[N];
bool vis[N];
void dfs(int u,int fa){
	d[u]=d[fa]+1;
	up[u][0]=fa;
	for(int i=1;i<20;i++)up[u][i]=up[up[u][i-1]][i-1];
	for(int v:e[u])if(v!=fa)dfs(v,u);
}
int dis(int u,int v){
	int rs=0;
	if(d[u]<d[v])swap(u,v);
	for(int i=19;i>=0;i--){
		if(d[up[u][i]]>=d[v])u=up[u][i],rs+=(1<<i);
	}
	if(u==v)return rs+1;
	for(int i=19;i>=0;i--){
		if(up[u][i]!=up[v][i])u=up[u][i],v=up[v][i],rs+=(1<<i+1);
	}
	return rs+3;
}
void dfs2(int u,int fa){
	for(int v:e[u]){
		if(v==fa)continue;
		dfs2(v,u);
		for(int x:ans[v])ans[u].push_back(x+1);
		if(ans[v][0])ans[u].push_back(1);
	}
	if(ans[u].size()==0)ans[u].push_back(0);
	sort(ans[u].begin(),ans[u].end(),[](int x,int y){return x>y;});
}
bool cmp(int a,int b){
	for(int i=0;i<min(ans[a].size(),ans[b].size());i++){
		if(ans[a][i]>ans[b][i])return 1;
		if(ans[a][i]<ans[b][i])return 0;
	}
	return ans[a].size()>ans[b].size();
}
void df5(int u,int fa){
	mx[u]=0;
	d[u]=d[fa]+1;
	f[u]=fa;
	for(int v:e[u]){
		if(v==fa)continue;
		df5(v,u);
		mx[u]=max(mx[u],mx[v]+1);
	}
}
void Add(int u,int v){
	for(;u<=n;u+=(u&-u))C[u]+=v;
}
int pre(int u){
	int rs=0;
	for(;u;u-=(u&-u))rs+=C[u];
	return rs;
}
void add(int u,int fa,int x){
	if(x){
		Add(1,1);
		Add(x+1,-1);
	}
	MX=max(MX,x);
	for(int v:e[u])if(v!=fa)add(v,u,x+1);
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	cin>>m;
	if(c==1){
		int rt=1;
		for(int i=2;i<=n;i++){
			if(e[i].size()>e[rt].size())rt=i;
		}
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			int cntx=0,cnty=0,ans=0;
			X[++cntx]=s;
			Y[++cnty]=t;
			if(ox&&t!=s){
				if(s!=rt&&t!=rt)X[++cntx]=rt;
				X[++cntx]=t;
			}
			if(oy&&t!=s){
				if(s!=rt&&t!=rt)Y[++cnty]=rt;
				Y[++cnty]=s;
			}
			for(int x=1;x<=cntx;x++){
				for(int y=1;y<=cnty;y++){
					if(X[x]==rt)ans+=(Y[y]==rt||r>=2);
					else{
						if(r==1)ans+=(Y[y]==X[x]);
						else if(r==2)ans+=(Y[y]==rt||Y[y]==X[x]);
						else ans++;
					}
				}
			}
			cout<<ans<<'\n';
		}
		return 0;
	}
	if(c==2){
		dfs(1,0);
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0)cout<<(s==t)<<'\n';
			else if(ox==1&&oy==1)cout<<dis(s,t)<<'\n';
			else cout<<"1\n";
		}
		return 0;
	}
	if(c==5||c==6){
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			dfs2(s,0);
			for(int j=1;j<=m;j++)if(cmp(j,i))r--;
			cout<<(r>0)<<'\n';
			for(int j=1;j<=n;j++)ans[j].clear();
		}
		return 0;
	}
	if(c==7||c==8){
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			df5(s,0);
			int ans=0,tot=0,id;
			for(int j=1;j<=n;j++){
				if(mx[j]>mx[t])ans++;
				if(mx[j]==mx[t]){
					tot++,MX=0;
					add(j,f[j],1);
					for(int x=1;x<=MX;x++){
						D[tot].push_back({x,pre(x)});
					}
					for(int x=1;x<=MX;x++)C[x]=0;
					sort(D[tot].begin(),D[tot].end(),[](PII b,PII B){return b>B;});
					if(j==t)id=tot;
				}
			}
			for(int j=0;j<D[id].size();j++){
				for(int x=1;x<=tot;x++){
					if(vis[x])continue;
					if(D[x].size()<=j)vis[x]=1;
					if(D[x][j]>D[id][j])vis[x]=1,ans++;
					if(D[x][j]<D[id][j])vis[x]=1;
				}
			}
			for(int j=1;j<=tot;j++)if(!vis[j]&&D[j].size()>D[id].size())ans++;
			cout<<(ans<r)<<'\n';
			for(int j=1;j<=tot;j++)D[j].clear(),vis[j]=0;
		}
		return 0;
	}
	return 0;
}

