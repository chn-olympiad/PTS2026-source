#include <iostream>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <cstring>
#include <cstdlib>
#include <bitset>
#include <stack>
#include <queue>
#include <vector>
#include <array>
#include <map>
#define ll long long
#define FOR(i,m,n) for(long long i=m;i<=n;i++)
#define FRO(i,m,n) for(long long i=m;i>=n;i--)
#define pll pair<long long,long long>
using namespace std;
const ll N=2e5+5;
vector<ll>g[N];
ll rnk[N],vis[N],cnt[N];
void solve1(){
	ll n,rt=1;
	cin>>n;
	FOR(i,1,n)cnt[i]=0;
	FOR(i,1,n-1){
		ll x,y;
		cin>>x>>y;
		cnt[x]++;cnt[y]++;
	}
	FOR(i,1,n)if(cnt[i]>1)rt=i;
	ll q;
	cin>>q;
	while(q--){
		ll ox,oy,s,t,r;
		cin>>s>>t>>ox>>oy>>r;
		if(s==t){
			cout<<1<<'\n';
		}
		else if(s==rt||t==rt){
			r=min(r,2ll);
			if(ox==0&&oy==0){
				cout<<r-1<<'\n';
			}
			else if(ox==1&&oy==0){
				cout<<r<<'\n';
			}
			else if(ox==1&&oy==1){
				cout<<2*r<<'\n';
			}
			else if(ox==0&&oy==1){
				cout<<r<<'\n';
			}
		}
		else {
			r=min(r,3ll);
			if(ox==0&&oy==0){
				cout<<(r==3?1:0)<<'\n';
			}
			else if(ox==1&&oy==0){
				cout<<r<<'\n';
			}
			else if(ox==0&&oy==1){
				cout<<r<<'\n';
			}
			else {
				cout<<3*r+(r==2)<<'\n';
			}
		}
	}
	return ;
}
__int128 a[2005][2005];
ll rt;
void dfs(ll x,ll f){
	a[rt][x]=1;
	for(ll y:g[x]){
		if(y==f)continue;
		dfs(y,x);
		a[rt][x]+=a[rt][y]*12;
	}
}
ll dep[N],fa[N][23];
void lcadfs(ll x){
	dep[x]=dep[fa[x][0]]+1;
	FOR(i,1,22)fa[x][i]=fa[fa[x][i-1]][i-1];
	for(ll y:g[x]){
		if(fa[x][0]==y)continue;
		fa[y][0]=x;lcadfs(y);
	}
}
ll lca(ll u,ll v){
	if(dep[u]<dep[v])swap(u,v);
	ll x=dep[u]-dep[v];
	FRO(i,22,0)if((1ll<<i)&x)u=fa[u][i],x-=(1ll<<i);
	if(u==v)return u;
	FRO(i,22,0)if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
void solve2(){
	ll n;
	cin>>n;
	FOR(i,1,n-1){
		ll x,y;
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	lcadfs(1);
//	FOR(i,1,n)cout<<dep[i]<<" ";
	ll q;
	cin>>q;
	while(q--){
		ll ox,oy,s,t,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==oy&&ox==0){
			cout<<(s==t)<<'\n';
		}
		else if(ox==0||oy==0)cout<<1<<'\n';
		else cout<<(dep[s]+dep[t]-2*dep[lca(s,t)]+1)<<'\n';
	}
	
	
	return ;
}
map<pll,ll>m;
void solve3(){
	ll n;
	cin>>n;
	FOR(i,1,n-1){
		ll x,y;
		cin>>x>>y;
		if(x>y)swap(x,y);
		m[{x,y}]=1; 
	}
	ll q;
	cin>>q;
	while(q--){
		ll ox,oy,s,t,r;
		cin>>s>>t>>ox>>oy>>r;
		if(s>t)swap(s,t);
		if(s==t||m[{s,t}])cout<<"1\n";
		else cout<<"0\n";
	}
	
	return ;
}

void solve4(){
	ll n;
	cin>>n;
	FOR(i,1,n-1){
		ll x,y;
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	FOR(i,1,n)rt=i,dfs(i,0);
//	FOR(i,1,n)cout<<g[i].size()<<endl;
	ll q;
	cin>>q;
	while(q--){
		ll ox,oy,s,t,r;
		cin>>s>>t>>ox>>oy>>r;
		ll rnk=1;
		FOR(i,1,n){
			if(a[s][t]<a[s][i])rnk++;
		}
		cout<<(rnk<=r)<<'\n';
	}
	
	
	return ;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ll c;
	cin>>c;
	if(c==1)solve1();
	else if(c==2)solve2();
	else if(c==3||c==4)solve3();
	else solve4();
//	else solve();


	return 0;
}
/*

I love you.

*/































