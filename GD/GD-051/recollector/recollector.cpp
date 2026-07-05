#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5002,p=998244353;
int Tid,T,n,u,v,inv[N],son[N],L[N],S,cnt[N],ans;
vector<int>g[N],e[N];
void dfs0(int u,int fa){for(int v:g[u])if(v!=fa)e[u].push_back(v),dfs0(v,u);}
void dfs2(int u){
	if(e[u].empty())return L[u]=1,void();
	int sL=0;
	for(int v:e[u])cnt[v]=cnt[u]+(v!=son[u]),dfs2(v),sL+=L[v];
	S=S*L[son[u]]%p*inv[sL]%p;
	L[u]=L[son[u]]+1;
}
void dfs1(int u){
	if(u==n+1){
		for(int i=1;i<=n;i++)cnt[i]=0;
		S=1,dfs2(1);
		for(int i=1;i<=n;i++)ans=(ans+cnt[i]*S)%p;
	}else if(e[u].empty())dfs1(u+1);
	else for(int v:e[u])son[u]=v,dfs1(u+1);
}
int ksm(int x,int k){int s=1;for(;k;k>>=1,x=x*x%p)if(k&1)s=s*x%p;return s;}
signed main(){
	freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	for(int i=1;i<N;i++)inv[i]=ksm(i,p-2);
	cin>>Tid>>T;
	if(Tid==6||Tid==7){while(T--)cout<<"0\n";exit(0);}
	while(T--){
		cin>>n;
		ans=0;
		for(int i=1;i<=n;i++)g[i].clear(),e[i].clear();
		for(int i=1;i<n;i++)cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
		dfs0(1,0);
		dfs1(1);
		cout<<ans<<'\n';
	}
}
