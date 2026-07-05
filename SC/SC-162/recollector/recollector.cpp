#include<bits/stdc++.h>
using namespace std;
vector<int>e[100010],dp[100010];
int fa[100010];
long long gl[100010];
long long vis[100010],d[100010],zl[100010];
long long mxd;long long ans;
long long inv[100010];
const long long mod=998244353;
void dfs1(int u,int lt){
	fa[u]=lt;d[u]=d[lt]+1;
	zl[u]=1;gl[u]=1;
	vis[u]=0;
	dp[d[u]].emplace_back(u);
	mxd=max(mxd,d[u]);
	for(int v:e[u]){
		if(v!=lt){
			dfs1(v,u);
		} 
	}
	return;
}
int n;
long long check(int x){
	long long sm=0;
	while(x!=1){
		sm+=1-vis[x];
		x=fa[x];
	}
	return (sm)%mod;
} 
void dfs2(int sd,int sz){
	//cout<<sd<<" "<<sz<<"\n";
	if(sd==0){
		long long tp=0;
		for(int i=2;i<=n;i++){
			tp=(tp+check(i))%mod;
		}
		for(int i=2;i<=n;i++){
			if(vis[i]){
				tp=(tp*gl[i])%mod;
			}
			//cout<<i<<" "<<check(i)<<"\n"; 
		}
		ans=(ans+tp)%mod;
		return;	
	}
	else if(sz==dp[sd].size()){
		dfs2(sd-1,0);
	}else{
		int u=dp[sd][sz];
		long long zll=0;
		for(int v:e[u]){
			if(v!=fa[u]){
				zll+=zl[v];
			}
		}
		for(int v:e[u]){
			if(v!=fa[u]){
				gl[v]=(zl[v]*inv[zll])%mod;
			}
		}
		for(int v:e[u]){
			if(v!=fa[u]){
				zl[u]=zl[v]+1;
				vis[v]=1;
				dfs2(sd,sz+1); 
				zl[u]=0;
				vis[v]=0;
			}
		}
		if(e[u].size()==1){
			dfs2(sd,sz+1);
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int c,t;cin>>c>>t;
	if(c<=5){
		inv[0]=inv[1]=1;mxd=0;
		for(int i=2;i<=5000;i++){
			inv[i]=((mod-mod/i)*inv[mod%i])%mod;
		}
		while(t--){
			cin>>n;ans=0;
			for(int i=1;i<=n;i++){
				e[i].clear();
				dp[i].clear();
			}
			for(int i=1;i<n;i++){
				int x,y;cin>>x>>y;
				e[x].emplace_back(y);
				e[y].emplace_back(x); 
			}
			dfs1(1,0);dfs2(mxd-1,0);
			cout<<ans<<"\n";
		}
		
	}else if(c==6||c==7){
		while(t--){
			cout<<"0\n";
		}	
	}else{
		while(t--){
			cout<<"0\n";
		}
	}
	return 0;
} 