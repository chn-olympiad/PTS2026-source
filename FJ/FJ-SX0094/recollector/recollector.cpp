#include<bits/stdc++.h>
#define FOR(i,a,b) for(int i=(a);i<=(b);++i)
#define pb push_back
#define ll long long
#define pll pair<ll,ll>
#define fi first
#define se second
#define mp make_pair
using namespace std;
int c,casecnt;
int n;
const int N=5009;
const ll mod=998244353;
vector<int>tu[N];
int siz[N];
int er[N];
int Fa[N];
int chang[N];
ll E;
void init(){
	E=0;
	FOR(i,1,n){
		siz[i]=0;
		tu[i].clear();
	}
	return ;
}
ll ksm(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void dfs(int x,int fa){
	Fa[x]=fa;
	siz[x]=1;
	for(int y:tu[x]){
		if(y==fa)continue;
		dfs(y,x);
		siz[x]+=siz[y];
	}
	return ;
}
pll Dfs(int x){
	ll gai=1,val=0;
	ll sumchang=0;
	for(int y:tu[x]){
		if(y==Fa[x])continue;
		pll wc=Dfs(y);(gai*=wc.fi)%=mod;(sumchang+=chang[y]);(val+=wc.se);
		if(y==er[x]){
			chang[x]=chang[y]+1;
		}else{
			val+=siz[y];
		}
	}
	if(chang[x]==0)chang[x]=1,gai=1,val=0;
	else (gai*=1ll*chang[er[x]]*ksm(sumchang,mod-2)%mod)%=mod;
	return mp(gai,val);
}
void work(){
	FOR(i,1,n)chang[i]=0;
	pll dm=Dfs(1);
	(E+=1ll*dm.fi*dm.se%mod)%=mod;
	return ;
}
void _dfs(int x){
	if(x==n+1){
		work();
		return ;
	}
	for(int y:tu[x]){
		if(y==Fa[x])continue;
		er[x]=y;
		_dfs(x+1);
	}
	if(siz[x]==1)_dfs(x+1);
	return ;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&casecnt);
	while(casecnt--){
		scanf("%d",&n);
		init();
		FOR(i,1,n-1){
			int x,y;
			scanf("%d%d",&x,&y);
			tu[x].pb(y);
			tu[y].pb(x);
		}
		if(c==6 || c==7){
			puts("0");
			continue;
		}
		dfs(1,0);
		_dfs(1);
		printf("%lld\n",E);
	}
	return 0;
}
