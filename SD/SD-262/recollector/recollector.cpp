#include <bits/stdc++.h>

using namespace std;

#define int long long
//#define ll long long 
#define pii pair<int,int>
#define fi first
#define se second
#define pb emplace_back
#define piii pair<int,pair<int,int>> 

const int N=5010,mod=998244353;

bool *BE;

pii dp[N][N],g[N],g1[N],G[N],G1[N],pr[N],ls[N];

int siz[N],d[N],c,t,n,u,v,p[N],id,inv[N];

int power(int a,int b){
	int ans=1;
	while(b){
		if(b%2)ans=ans*a%mod;
		b/=2;a=a*a%mod;
	}
	return ans;
}

vector<int> f[N]; 

bool cmp(int a,int b){
	return siz[a]>siz[b];
}

void dfs(int u,int f1){
	siz[u]=1;d[u]=0;
	for(int v:f[u]){
		if(v==f1)continue;
		dfs(v,u);
		siz[u]+=siz[v];
		d[u]=max(d[u],d[v]+1);
	}
	if(u!=1&&f[u].size()==1){// 是叶子 
		dp[u][1]={1,0};
		d[u]=1; 
		return ;
	}
	id=0;
	for(int v:f[u]){
		if(v==f1)continue;
		p[++id]=v;
	}
	sort(p+1,p+1+id,cmp);
	for(int o=1;o<=id;o++){
		for(int i=0;i<=siz[u];i++)g[i]={0,0};
		g[0]={1,0};//链长为 u 的 期望和 轻边的 期望 
		int la=0;
		for(int i=1;i<=id;i++){//儿子的个数 
			if(i==o)continue;
			int v=p[i];
			for(int l=0;l<=la+d[v];l++)
			g1[l]={0,0};
			for(int l=0;l<=la;l++)
			for(int j=1;j<=d[v];j++){
				g1[l+j]={(g1[l+j].fi+g[l].fi*dp[v][j].fi)%mod,
				(g1[l+j].se+g[l].se*dp[v][j].fi+g[l].fi*dp[v][j].se+dp[v][j].fi*g[l].fi%mod*siz[v]%mod)%mod};
			}
			for(int l=0;l<=la+d[v];l++)
			g[l]=g1[l];
			la+=d[v];
		}
//		cout<<p[o]<<" !\n";
//		for(int l=0;l<=la;l++){
//			cout<<g[l].fi<<' '<<g[l].se<<"\n"; 
//		}
		la++;
		int o1=p[o];
		for(int i=0;i<=la;i++){
			for(int j=1;j<=d[o1];j++)
			dp[u][j+1]={(dp[u][j+1].fi+(g[i].fi*dp[o1][j].fi%mod*j%mod*inv[i+j]%mod))%mod,
			(dp[u][j+1].se+(g[i].se*dp[o1][j].fi+g[i].fi*dp[o1][j].se)%mod*j%mod*inv[i+j]%mod)%mod};
		}
	}
}

bool *ED;

signed main(){
//	cerr<<abs(&ED-&BE)/1024.0/1024.0;
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	for(int i=1;i<=5001;i++)
	inv[i]=power(i,mod-2);
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			f[u].pb(v);
			f[v].pb(u);
		}
		dfs(1,0);
		int ans=0;
		for(int i=1;i<=n;i++){
			ans=(ans+dp[1][i].se)%mod;
		}
		cout<<ans<<"\n"; 
		for(int i=1;i<=n;i++)
		f[i].clear();
		for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
		dp[i][j]={0,0};
	}
	return 0;
}
