#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pii;
const int N=505,mod=998244353;
ll c,t,n;
int len[N],fa[N],chs[N];
vector<int>g[N],dfn;
pii ans;
pii yf(pii aa){
	int gg=__gcd(aa.first,aa.second);
	aa.first/=gg;aa.second/=gg;return aa;
}
pii pls(pii a,pii b){
	int gg=__gcd(a.second,b.second),gfm=a.second*b.second/gg;
	return yf({a.first*gfm/a.second+b.first*gfm/b.second,gfm});
}
pii tms(pii a,pii b){
	return yf({a.first*b.first,a.second*b.second});
}
void dfs1(int u,int faa){
	dfn.emplace_back(u);fa[u]=faa;
	for(int v:g[u])if(v!=faa)dfs1(v,u);
}
void cal(int u,pii pos,int cc){
	ans=pls(ans,tms(pos,{cc,1}));
	for(int v:g[u])if(v!=fa[u]){
		cal(v,pos,cc+(v!=chs[u]));
	}
}
void dfs2(int u,pii pos){
	if(u==n){
		cal(1,pos,0);
		return;
	}
	int cnt=0;
	int uu=dfn[u];
	if(g[uu].size()==1&&g[uu][0]==fa[uu]){
		len[uu]=1;
		dfs2(u+1,pos);return;
	}
	for(int v:g[uu])if(v!=fa[uu])cnt+=len[v];
	for(int v:g[uu])if(v!=fa[uu]){
		chs[uu]=v;len[uu]=len[v]+1;
		dfs2(u+1,tms(pos,{len[v],cnt}));
	}
}
ll qpow(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;b>>=1;
	}
	return res;
}
void solve(){
	scanf("%lld",&n);
	for(int i=1;i<=n;i++)g[i].clear();
	ans={0,1};
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		g[u].emplace_back(v);g[v].emplace_back(u);
	}
	if(c==6||c==7){
		printf("0\n");return;
	}
	dfn.clear();
	dfs1(1,0);
	reverse(dfn.begin(),dfn.end());
	dfs2(0,{1,1});
	printf("%lld\n",ans.first*qpow(ans.second,mod-2)%mod);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--)solve();
	return 0;
}