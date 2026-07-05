#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll maxn=1e5+5;
ll c,n,q,rt,fa[maxn][20],dep[maxn];
vector<ll> G[maxn];
ll calc(ll r,ll p){
	if(r==p) return 1;
	if(r==rt||p==rt) return 2;
	return 3;
}
void dfs(ll u,ll fath){
	dep[u]=dep[fath]+1;
	for(ll v:G[u]){
		if(v==fath) continue;
		fa[v][0]=u;
		dfs(v,u);
	}
	return;
}
ll dis(ll x,ll y){
	ll u=x,v=y;
	if(dep[x]<dep[y]) swap(x,y);
	for(ll i=18;i>=0;i--)
		if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
	for(ll i=18;i>=0;i--)
		if(fa[x][i]!=fa[y][i]){x=fa[x][i];y=fa[y][i];}
	if(x!=y){x=fa[x][0];y=fa[y][0];}
	return dep[u]-dep[x]+dep[v]-dep[y]+1;
}
	
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>n;
	for(ll i=1;i<n;i++){
		ll u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	cin>>q;
	if(c==1){
		for(ll i=1;i<=n;i++)
			if((ll)G[i].size()==n-1) rt=i;
		while(q--){
			ll s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(calc(s,t)<=r) cout<<"1\n";
				else cout<<"0\n";
			}
			if(ox==1&&oy==0){
				ll ans=0;
				if(s==t) ans=(calc(s,t)<=r);
				else if(s==rt||t==rt) ans=(calc(s,t)<=r)+(calc(t,t)<=r);
				else ans=(calc(s,t)<=r)+(calc(rt,t)<=r)+(calc(t,t)<=r);
				cout<<ans<<"\n";
			}
			if(ox==0&&oy==1){
				ll ans=0;
				if(s==t) ans=(calc(s,t)<=r);
				else if(s==rt||t==rt) ans=(calc(s,t)<=r)+(calc(s,s)<=r);
				else ans=(calc(s,t)<=r)+(calc(s,rt)<=r)+(calc(s,s)<=r);
				cout<<ans<<"\n";
			}
			if(ox==1&&oy==1){
				ll ans=0;
				if(s==t) ans=(calc(s,t)<=r);
				else if(s==rt||t==rt) ans=(calc(s,t)<=r)+(calc(s,s)<=r)+(calc(t,s)<=r)+(calc(t,t)<=r);
				else ans=(calc(s,t)<=r)+(calc(rt,t)<=r)+(calc(t,t)<=r)+(calc(s,rt)<=r)
				+(calc(rt,rt)<=r)+(calc(t,rt)<=r)+(calc(s,s)<=r)+(calc(rt,s)<=r)+(calc(t,s)<=r);
				cout<<ans<<"\n";
			}
		}
		return 0;
	}
	dfs(1,0);fa[1][0]=0;
	for(ll len=1;len<=18;len++)
		for(ll i=1;i<=n;i++)
			fa[i][len]=fa[fa[i][len-1]][len-1];
	while(q--){
		ll s,t,ox,oy,r,ans=0;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0) ans=(s==t);
		if((ox==0&&oy!=0)||(ox!=0&&oy==0)) ans=1;
		if(ox==1&&oy==1) ans=dis(s,t);
		cout<<ans<<"\n";
	}
	return 0;
}
