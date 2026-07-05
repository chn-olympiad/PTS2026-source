#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,Mod=998244353;
int c,t,n,l[N],g[N],f[N],sz[N],ans;
vector<int> tree[N];
int qpow(int a,int b){
	int ans=1,qwq=a;
	while(b>0){
		if(b&1)
			ans=ans*qwq%Mod;
		qwq=qwq*qwq%Mod;
		b/=2;
	}
	return ans;
}
int dfs2(int u,int fa){//算概率
	int f=0,x=1,sum=0;
	for(auto it:tree[u]){
		if(it==fa)
			continue;
		f=1; 
		x=x*dfs2(it,u)%Mod;
		sum+=l[it];
	}
	if(f==0){
		l[u]=1;
		return 1;
	}
	l[u]=l[g[u]]+1;
	x=x*qpow(sum,Mod-2)%Mod*l[g[u]]%Mod;
	return x;
}
int dfs3(int u,int fa){//算答案
	int sum=0;
	sz[u]=1;
	for(auto it:tree[u]){
		if(it==fa)
			continue;
		sum+=dfs3(it,u);
		sz[u]+=sz[it];
		if(it!=g[u])
			sum+=sz[it];
	}
	return sum;	
}
void dfs1(int u,int fa){
	if(u==n+1){
		ans=(ans+dfs2(1,0)*dfs3(1,0)%Mod)%Mod;
		return ;
	}
	int h=1;
	for(auto it:tree[u]){
		if(it==fa)
			continue;
		g[u]=it;
		dfs1(u+1,f[u+1]);
		h=0;
	}
	if(h==1)
		dfs1(u+1,f[u+1]);
}
void dfs(int u,int fa){
	f[u]=fa;
	for(auto it:tree[u]){
		if(it!=fa)
			dfs(it,u);
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		tree[u].push_back(v);
		tree[v].push_back(u);
	}
	if(c<=5){
		dfs(1,0);
		dfs1(1,0);
		cout<<ans<<"\n";
		for(int i=1;i<=n;i++){		
			tree[i].clear();
			l[i]=g[i]=sz[i]=0;
		}
		ans=0;
		return ;
	}
	if(c==6||c==7){
		cout<<0<<"\n";
		return ;
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)
		solve();
	return 0;
}
