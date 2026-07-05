#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353;

struct EDGE{
	int nxt,to;
	ll w;
};

int n;
EDGE edge[10005];int head[5005],tot;
ll tre_dep[5005],dp[5005][5005];

ll qpow(ll a,ll b){
	ll res=1;
	while(b!=0){
		if (b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}

void init(){
	tot=0;
	for (int i=1;i<=n;i++) {
		tre_dep[i]=0;
		head[i]=-1;
		for (int j=0;j<=n;j++) dp[i][j]=0;
	}
}

void add_Edge(int u,int v){
	edge[++tot].nxt=head[u];
	edge[tot].to=v;
	head[u]=tot;
}



void dfs(int u,int fa){
	ll sum=0;
	for (int i=head[u];~i;i=edge[i].nxt){
		int v=edge[i].to,w;
		if (v==fa) continue;
		dfs(v,u);
		sum+=tre_dep[v];sum%=mod;
	}
	ll inv=qpow(sum,mod-2);
	for (int i=head[u];~i;i=edge[i].nxt){
		int v=edge[i].to;
		if (v==fa) continue;
		edge[i].w=tre_dep[v]*inv%mod;
		tre_dep[u]=tre_dep[v]*edge[i].w%mod;
	}++tre_dep[u];tre_dep[u]%=mod;
}

void dfs2(int u,int fa){
	for (int i=head[u];~i;i=edge[i].nxt){
		int v=edge[i].to;ll w=edge[i].w;
		if (v==fa) continue;
		for (int j=0;j<n;j++){
			dp[v][j]=w*dp[u][j]%mod+(1+mod-w)*dp[u][j-1]%mod;
			dp[v][j]=dp[v][j]%mod;
		}
		dfs2(v,u);
	}
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int _,__;
	cin>>__>>_;
	while(_--){
		cin>>n;
		init();
		for (int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add_Edge(u,v);
			add_Edge(v,u);
		}
		dfs(1,0);
		dp[1][0]=1;
		dfs2(1,0);

		int ans=0;
		for (int i=2;i<=n;i++){
			ll res=0;
			for (int j=0;j<n;j++){
				res+=dp[i][j]*j%mod;
				if (res>mod) res-=mod;
			}
			ans+=res;
			ans%=mod;
		}ans%=mod;
		cout<<ans<<"\n";
	}
}/*
0 1
5
1 2
1 3
2 4
2 5
*/