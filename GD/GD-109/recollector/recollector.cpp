#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5005,mod=998244353;
vector<int>e[N];
int ans,dep[N],n,a[N],sz[N];
map<int,int>dp[N];
int ksm(int x,int y){
	int res=1;
	while(y){
		if(y%2){
			res=1ll*res*x%mod;
		}
		x=1ll*x*x%mod;
		y/=2;
	}
	return res;
}
void js(int id,int f,int fa,int c,int s){
	if(id>e[f].size()-1){
		for(int i=0;i<e[f].size();i++){
			int y=e[f][i];
			if(y==fa)continue;
			int res=1ll*a[i]*ksm(c,mod-2)%mod*s%mod;
			dp[f][a[i]+1]=(dp[f][a[i]+1]+res)%mod;
			ans=(ans+1ll*(sz[f]-1-sz[y])*res%mod)%mod;
		}
		return ;
	}
	int x=e[f][id];
	if(x==fa){
		js(id+1,f,fa,c,s);
		return ;
	}
	for(auto u:dp[x]){
		int k=u.first;
		a[id]=k;
		js(id+1,f,fa,c+k,1ll*s*u.second%mod);
	}
}
void dfs(int x,int f){
	sz[x]=1;
	dep[x]=dep[f]+1;
	if(e[x].size()<=1&&x!=1){
		dp[x][1]=1;
		return ;
	}
	for(int y:e[x]){
		if(y==f)continue;
		dfs(y,x);
		sz[x]+=sz[y];
	}
	js(0,x,f,0,1);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t;
	cin>>t>>t;
	while(t--){
		ans=0;
		cin>>n;
		for(int i=1;i<=n;i++){
			e[i].clear();
			dp[i].clear();
		}
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		dfs(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}
