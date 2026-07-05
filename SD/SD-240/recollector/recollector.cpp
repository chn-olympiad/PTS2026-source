#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
vector<int>e[5005];
int n;
long long t[5005],f[5005],sz[5005],vis[5005];
vector<pair<long long,int>>g[5005];//g[u][k]：u节点在重链上并且长为k的可能性 first长度 
long long ksm(long long a,long long b){
	long long ans=1;
	while(b!=0){
		if(b%2)ans=ans*a%mod;
		a*=a;
		a%=mod;
		b/=2;
	}
	return ans;
}
long long inv(long long a){
	return ksm(a,mod-2);
}
void zh(int u,int fa,int id,long long sum,long long p){
//	cout<<u<<" "<<id<<" "<<e[u].size()<<endl;
	if(e[u][id]==fa)id++;
	if(id>=e[u].size()){
		for(int i=1;i<=n;i++){
			int k=vis[i];
			if(k==-1)continue;
			f[i]+=(inv(sum)*g[i][k].first%mod)*p%mod;
			f[i]%=mod;
//			if(u==1)cout<<sum<<" "<<g[i][k].second<<" "<<p<<endl;
			t[g[i][k].first+1]+=f[i];
			t[g[i][k].first+1]%=mod;
		}
		return ;
	}
	int v=e[u][id];
//	if(u==1)cout<<p<<"???";
	for(int i=0;i<g[v].size();i++){
		vis[v]=i;
		zh(u,fa,id+1,(sum+g[v][i].first)%mod,p*g[v][i].second%mod);
		vis[v]=-1;
	}
	return ;
}
void dfs(int u,int fa){
	sz[u]=1;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa)continue;
		dfs(v,u);
		sz[u]+=sz[v];
	}
	if(e[u].size()==1&&u!=1)g[u].push_back({1,1});
	else { 
		zh(u,fa,0,0,1);
		for(int i=1;i<=n;i++){
			if(t[i]!=0)g[u].push_back({i,t[i]});
			t[i]=0;
		}
	}
//	for(int )
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		cin>>n;
		int flag=1;
		for(int i=1;i<=n;i++)vis[i]=-1,e[i].clear(),f[i]=t[i]=sz[i]=0,g[i].clear();
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			if(u!=i||v!=i+1)flag=0;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		f[1]=1;
		if(flag)cout<<0<<endl;
		else {
			dfs(1,0);
			long long ans=0;
			for(int i=2;i<=n;i++){
				ans+=((1ll-f[i]+mod)%mod)*sz[i]%mod;
				ans%=mod;
			}
			cout<<ans<<endl;
		}
	}
	return 0;
}

