#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005,MOD=998244353;
int n,f[N][N],siz[N],f1[N][N],f2[N][N],cd[N],inv[N],ans;
vector<int> g[N];
void add(int &x,int y){
	x=((x+y)>=MOD?x+y-MOD:x+y);
}
void dfs(int u,int fa){
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(v==fa){
			swap(g[u][i],g[u][0]);
			break;
		}
	}
	for(int v:g[u]){
		if(v==fa)continue;
		dfs(v,u);
	}
	f1[0][0]=1;
	siz[u]=1;
	int sum=0;
	for(int l=1;l<g[u].size();l++){
		int v=g[u][l];
		for(int i=0;i<=sum+siz[v];i++)f1[l][i]=0;
		for(int i=0;i<=sum;i++){
			for(int j=1;j<=siz[v];j++){
				add(f1[l][i+j],f1[l-1][i]*f[v][j]%MOD);
			}
		}
		sum+=siz[v];
		siz[u]+=siz[v];
	}
	f2[g[u].size()][0]=1;
	sum=0;
	for(int l=g[u].size()-1;l>=1;l--){
		int v=g[u][l];
		for(int i=0;i<=sum+siz[v];i++)f2[l][i]=0;
		for(int i=0;i<=sum;i++){
			for(int j=1;j<=siz[v];j++){
				add(f2[l][i+j],f2[l+1][i]*f[v][j]%MOD);
			}
		}
		sum+=siz[v];
	}
	sum=0;
	for(int l=1;l<g[u].size();l++){
		int v=g[u][l];
		if(v==fa)continue;
		for(int i=0;i<=siz[u];i++)cd[i]=0;
		for(int i=0;i<=sum;i++){
			for(int j=0;j<=siz[u]-1-sum-siz[v];j++){
				add(cd[i+j],f1[l-1][i]*f2[l+1][j]%MOD);
			}
		}
		
		for(int i=0;i<=siz[u]-siz[v];i++){
//			cout<<u<<" "<<v<<" "<<i<<" "<<cd[i]<<" @@@\n";
			if(cd[i]==0)continue;
			for(int j=1;j<=siz[v];j++){
				if(f[v][j]==0)continue;
				add(f[u][j+1],cd[i]*f[v][j]%MOD*inv[i+j]%MOD*j%MOD);
				add(ans,cd[i]*f[v][j]%MOD*inv[i+j]%MOD*j%MOD*(siz[u]-siz[v]-1)%MOD);
//				cout<<j<<" "<<cd[i]*f[v][j]%MOD*inv[i+j]%MOD*j%MOD<<" "<<ans<<" ###\n";
			}
		}
		sum+=siz[v];
	}
	if(siz[u]==1)f[u][1]=1;
//	for(int i=0;i<=siz[u];i++){
//		cout<<u<<" "<<i<<" "<<f[u][i]<<" !!!\n";
//	}
}
int ksm(int x,int k){
	int anss=1;
	while(k){
		if(k&1)anss=anss*x%MOD;
		x=x*x%MOD;
		k=k/2;
	}
	return anss;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	
	inv[0]=1;
	for(int i=1;i<=5000;i++){
		inv[i]=ksm(i,MOD-2);
	}
	int CCC,T;
	cin>>CCC>>T;
	while(T--){
		cin>>n;
		for(int i=2;i<=n;i++){
			int x,y;
			cin>>x>>y;
			g[x].push_back(y);
			g[y].push_back(x);
		}
		g[1].push_back(0);
		dfs(1,0);
		cout<<ans%MOD<<"\n";
		ans=0;
		for(int i=0;i<=n;i++){
			g[i].clear();
			cd[i]=0;
			for(int j=0;j<=n;j++){
				f[i][j]=0;
			}
		}
	}
	
}
