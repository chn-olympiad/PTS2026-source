#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define pb push_back
#define fi first
#define se second
using namespace std;
int Time=clock();
bool mst;
const int N=5005;
const ll mod=998244353;
vector<int> G[N];
int c,T,n;
ll qpow(ll a,ll b){
	ll ans=1ll;
	while(b){
		if(b&1)  ans=ans*a%mod;
		a=a*a%mod,b>>=1;
	}
	return ans;
}
namespace sub1_2{
	int dep[25],pos[25],hson[25],len[25],fa[N];
	bool leaf[25];
	ll ans;
	void dfs1(int u){
		leaf[u]=1;
		for(int v:G[u]){
			if(v==fa[u])  continue;
			dep[v]=dep[u]+1,fa[v]=u,leaf[u]=0;
			dfs1(v);
		}
	}
	void calc(ll pp){
		for(int i=1;i<=n;i++){
			int p=i,cnt=0;
			while(p!=1){
				int f=fa[p];
				if(hson[f]!=p)  cnt++;
				p=f;
			}
			ans+=(pp*cnt%mod),ans%=mod;
		}
	}
	void dfs2(int a,ll p){
		if(a==n+1){
			calc(p);
			return ;
		}
		int u=pos[a];
		if(leaf[u]){
			len[u]=1;
			dfs2(a+1,p);
			return ;
		}
		int l=0;
		for(int v:G[u])
			if(v!=fa[u])  l+=len[v];
		for(int v:G[u]){
			if(v==fa[u])  continue;
			hson[u]=v,len[u]=len[v]+1;
			dfs2(a+1,p*len[v]%mod*qpow(l,mod-2)%mod);
		}
	}
	void solve(){
		ans=0;
		for(int i=1;i<=n;i++)
			dep[i]=hson[i]=len[i]=0,pos[i]=i;
		dep[1]=1;
		dfs1(1);
		sort(pos+1,pos+1+n,[](int a,int b){
			return dep[a]>dep[b];
		});
		dfs2(1,1);
		cout<<ans<<'\n';
	}
}
bool med;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)
			G[i].clear();
		bool flag=1;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			if(u!=i||v!=i+1)  flag=0;
			G[u].pb(v),G[v].pb(u);
		}
		if(n<=20)  sub1_2::solve();
		else if(flag)  cout<<"0\n";
	}
	// cerr<<"Time:"<<fixed<<setprecision(5)<<1.0*(clock()-Time)/CLOCKS_PER_SEC<<"s\n";
	// cerr<<"Memory:"<<fixed<<setprecision(5)<<1.0*(&med-&mst)/1024.0/1024.0<<"MB\n";
	return 0;
}