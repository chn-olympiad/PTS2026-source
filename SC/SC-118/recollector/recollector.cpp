#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5005;
const ll mod=998244353;
int c,t,n,cnt,h[N],sz[N],dep[N];
ll ans,p[N][N];
struct edge{
	int v,nx;
}e[N*2];
vector<pair<ll,int> >v;
void add(int u,int v){
	e[++cnt]={v,h[u]};
	h[u]=cnt;
}
ll Pow(ll x,ll y){
	ll sum=1;
	while(y){
		if(y%2){
			sum=sum*x%mod;
		}
		x=x*x%mod;
		y/=2;
	}
	return sum;
} 
void solve(int x,int fa,int rt){
	if(!x){
		if(v.empty()){
			p[rt][1]=1;
			return;
		}
		ll res=0,sum=1;
		for(int i=0;i<v.size();i++){
			res+=v[i].first;
			sum=sum*p[v[i].second][v[i].first]%mod;
		}
		res=Pow(res,mod-2);
		for(int i=0;i<v.size();i++){
			ans=(ans+(sz[rt]-sz[v[i].second]-1)*sum%mod*res%mod*v[i].first%mod)%mod;
			p[rt][v[i].first+1]=(p[rt][v[i].first+1]+sum*res%mod*v[i].first%mod)%mod;
		}
		return;
	}
	if(e[x].v==fa){
		solve(e[x].nx,fa,rt);
	}
	for(int i=1;i<=dep[e[x].v];i++){
		if(!p[e[x].v][i]){
			continue;
		}
		v.push_back({i,e[x].v});
		solve(e[x].nx,fa,rt);
		v.pop_back();
	}
}
void dfs(int x,int fa){
	sz[x]=dep[x]=1;
	for(int i=h[x];i;i=e[i].nx){
		if(e[i].v==fa){
			continue;
		}
		dfs(e[i].v,x);
		sz[x]+=sz[e[i].v];
		dep[x]=max(dep[x],dep[e[i].v]+1);
	}
	v.clear();
	solve(h[x],fa,x);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		memset(h,0,sizeof(h));
		memset(p,0,sizeof(p));
		ans=cnt=0;
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		dfs(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}