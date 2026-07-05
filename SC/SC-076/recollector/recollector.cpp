#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,mod=998244353,INF=2e9;
#define rep(i,l,r)	for(int i=(l);i<=(r);i++)
#define atrep(i,l,r)	for(int i=(r);i>=(l);i--)
vector<int>G[N];
int n;
int len[N],dep[N],ans[N],sz[N],fa[N],dp[N],tmp[N];
int sum[N];//sum 期望链长和
int qw[N];
void init(){
	rep(i,1,n)	G[i].clear();
	rep(i,1,n)	ans[i]=0;
	rep(i,1,n)	dep[i]=0;
	rep(i,1,n)	sum[i]=0;
}
int qp(int a,int b,int p){
	int res=1;
	while(b){
		if(b&1)	res=res*a%p;
		b>>=1,a=a*a%p;
	}
	return res;
}
void dfs(int u,int fat){
	len[u]=1,sz[u]=1;
	int lef=1;
	fa[u]=fat;
	for(auto v:G[u]){
		if(v==fat)	continue;
		lef=0;
		dep[v]=dep[u]+1;
		dfs(v,u);
		sz[u]+=sz[v];
		len[u]=max(len[u],len[v]+1);
	}
	if(lef){
		qw[u]=1;
		return;
	}
	for(auto v:G[u]){
		if(v==fat)	continue;
		sum[u]+=(qw[v]);
		sum[u]%=mod;
	}
	int invn=qp(sum[u],mod-2,mod);
	for(auto v:G[u]){
		if(v==fat)	continue;
		qw[u]+=(qw[v]+1)*qw[v]%mod*invn%mod;
		qw[u]%=mod;
	}
}

void solve(){
	cin>>n;
	init();
	rep(i,1,n-1){
		int a,b;
		cin>>a>>b;
		G[a].push_back(b);
		G[b].push_back(a);
	}	
	dfs(1,0);
	rep(i,2,n){
//		cout<<qw[i]<<" ";
		rep(p,0,dep[i])	dp[p]=0;
		rep(p,0,dep[i])	tmp[p]=0;
		dp[0]=1;
		int u=i;
		while(fa[u]!=0){
			int gl=qw[u]*qp(sum[fa[u]],mod-2,mod)%mod;
			rep(p,0,dep[i]){
				if(p-1>=0){
					tmp[p]=(dp[p]*gl%mod+dp[p-1]*(1-gl+mod)%mod)%mod;
				}else{
					tmp[p]=dp[p]*gl%mod;
				}
			}	
			rep(p,0,dep[i]){
				dp[p]=tmp[p];
			}
			u=fa[u];
		}
		rep(p,0,dep[i]){
			ans[i]+=dp[p]*p%mod;
			ans[i]%=mod;
		}
	}
	int res=0;
	rep(i,1,n)	res+=ans[i],res%=mod;
	cout<<res<<endl;
}
namespace baoli{
	int n;
	vector<int>G[N];
	int fa[N];
	int dis[N],ans[N];
	void init(){
		rep(i,1,n)	G[i].clear();
		rep(i,1,n)	ans[i]=0;
		rep(i,1,n)	fa[i]=0;
	}
	int son[N];
	void dfs(int u,int fat){
		fa[u]=fat;
		for(auto v:G[u]){
			if(v==fat)	continue;
			dfs(v,u);
		}
	}
	int len[N],gl[N];
	void zx(int u,int fa){
		len[u]=1,gl[u]=1;
		int all=0,lef=1;
		for(auto v:G[u]){
			if(v==fa)	continue;
			zx(v,u);
			lef=0;
			all+=len[v];
			gl[u]=gl[u]*gl[v]%mod;
		}
		if(lef==0){
			gl[u]=gl[u]*len[son[u]]%mod*qp(all,mod-2,mod)%mod;
			len[u]=len[son[u]]+1;	
		}
		
	}

	void get_dis(int u,int fa){
		for(auto v:G[u]){
			if(v==fa)	continue;
			if(v!=son[u]){
				dis[v]=dis[u]+1;
			}else dis[v]=dis[u];
			get_dis(v,u);
		}
		
	}
	void ps(int u){
		if(u==n+1){
			zx(1,0);
			dis[1]=0;
			get_dis(1,0);			
//			rep(i,1,n)	cout<<son[i]<<" ";
//			cout<<endl;
//			rep(i,1,n)	cout<<dis[i]<<" ";
//			cout<<endl;
//			rep(i,1,n)	cout<<gl[i]<<" ";
//			cout<<endl;			
			rep(i,1,n){
				ans[i]=(ans[i]+gl[1]*dis[i]%mod)%mod;
			}
			return;
		}
		int lef=1;
		for(auto v:G[u]){
			if(v==fa[u]){
				continue;
			}
			lef=0;
			son[u]=v;
			ps(u+1);
		}
		if(lef==1)	ps(u+1);
	}
	void solve(){
		cin>>n;
		init();
		rep(i,1,n-1){
			int a,b;
			cin>>a>>b;
			G[a].push_back(b);
			G[b].push_back(a);
		}	
		dfs(1,0);
		ps(1);
		int res=0;
		rep(i,1,n){
			res+=ans[i];
			res%=mod;
		}
		cout<<res<<endl;
	}
}
namespace subA{
	void solve(){
		cin>>n;
		init();
		rep(i,1,n-1){
			int a,b;
			cin>>a>>b;
			G[a].push_back(b);
			G[b].push_back(a);
		}	
		cout<<0<<endl;
	}
}
main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	rep(i,1,T){
		if(c>=1&&c<=5) baoli::solve();
		else if(c>=6&&c<=7){
			subA::solve();
		}else{
			solve();
		}
	}
}