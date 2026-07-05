#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
const int N=5010;
int c,t,n;
vector<int> a[N]; 
int siz[N],h[N],d[N];
int ksm(int a,int b){
	int res=1;
	while(b){
		if(b&1){
			res=(res*a)%mod;
		}
		a=(a*a)%mod;
		b>>=1;
	}	
	return res;
}
vector<int> len[N];
int dfn[N],tot,id[N],tp[N],cnt,f[N];
void dfs(int u,int fa){
	siz[u]=1;
	d[u]=d[fa]+1;
	for(int i=0;i<a[u].size();i++){
		int v=a[u][i];
		if(v!=fa){
			dfs(v,u);	
		}
	}
	
	
}
void dfs1(int u,int fa,int p){
	dfn[++tot]=u;
	id[u]=tot;
	f[u]=fa;
	tp[u]=p;
	if(h[u]){
		dfs1(h[u],u,p);
	}else{
//		len[tp[u]]=d[u]-d[tp[u]]+1;
	}
	for(int i=0;i<a[u].size();i++){
		int v=a[u][i];
		if(v!=fa&&v!=h[u]){
			dfs1(v,u,v);
		}	
	}
}
int P[N];
void get(int u,int fa){
	int sum=0;
	for(int i=0;i<a[u].size();i++){
		int v=a[u][i];
		if(v!=fa){
//			sum+=len[tp[v]];
		}
	}
	for(int i=0;i<a[u].size();i++){
		int v=a[u][i];
		if(v!=fa){
//			P[v]=(len[tp[v]]*ksm(sum,mod-2))%mod;
			get(v,u);
		}
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		int ff=0;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			a[u].push_back(v);
			a[v].push_back(u);
			if(u!=i||v!=i+1) ff=1;
		}
		if(!ff){
			cout<<0<<"\n";
			continue;
		}
		dfs(1,0);
		dfs1(1,0,1);
		get(1,0);
		int ans=0;
//		for(int i=1;i<=n;i++){
//			ans+=
//		}
		tot=0;
		for(int i=1;i<=n;i++){
//			tp[i]=siz[i]=h[i]=len[i]=0;
			a[i].clear();
		}
	}
	return 0;
}

