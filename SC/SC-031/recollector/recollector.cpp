#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

const int N=5e3+10,mod=998244353;

vector<int> e[N];

int kkk,T,n,ans=0,inv[N];

unordered_map<int,int> mp[N],sum[2];

int dep[N],siz[N];

void dfs(int u,int fa){
	dep[u]=dep[fa]+1,siz[u]=1,(ans+=dep[fa])%=mod;
	mp[u].clear();
	
	if(e[u].size()==1&&u!=1){
		mp[u][1]=1;
		return;
	}
	
	for(auto v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
	for(auto v:e[u]){
		if(v==fa) continue;
		int pl=0; sum[pl].clear();
		sum[pl][0]=1;
		for(auto nv:e[u]){
			if(v==nv||nv==fa) continue;
			pl^=1; sum[pl].clear();
			for(auto i:mp[nv]){
				int num=i.first,val=i.second;
				for(auto j:sum[pl^1]){
					int sm=j.first,pal=j.second;
					(sum[pl][sm+num]+=1ll*val*pal%mod)%=mod;
				}
			}
		}
		for(auto i:mp[v]){
			int num=i.first,val=i.second;
			for(auto j:sum[pl]){
				int sm=j.first,pal=j.second;
				int p=1ll*val*pal%mod*num%mod*inv[num+sm]%mod;
				(mp[u][num+1]+=p)%=mod;
				(ans+=mod-1ll*siz[v]*p%mod)%=mod;
			}
		}
	}
}

int quickpow(int a,int k){
	int res=1;
	while(k){
		if(k&1) res=1ll*res*a%mod;
		a=1ll*a*a%mod;
		k>>=1;
	}
	return res;
}

auto clear=[]()->void{
	ans=0;
	for(int i=1;i<=n;i++)
		e[i].clear();
};

int main(){
	#ifndef Klein
		freopen("recollector.in","r",stdin);
		freopen("recollector.out","w",stdout);
	#endif
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	for(int i=1;i<=5000;i++) inv[i]=quickpow(i,mod-2);
	
	cin>>kkk>>T;
	while(T--){
		cin>>n; clear();
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
