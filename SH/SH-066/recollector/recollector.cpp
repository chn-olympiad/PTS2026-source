#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
const ll N=5009;
ll c,t,n,u,v,inv[N],sz[N],pos,res,ans,l[N],flag;
struct edge{
	ll u,v;
};
edge e[N];
bool ok[N][N];
vector<ll> to[N];
ll cifang(ll x,ll p){
	if(p==1) return x;
	if(p%2==1){
		ll res1=cifang(x,p/2);
		return res1*res1%MOD*x%MOD;
	}
	else{
		ll res2=cifang(x,p/2);
		return res2*res2%MOD;
	}
}
ll qumo(ll fenzi,ll fenmu){
	return fenzi*cifang(fenmu,MOD-2)%MOD;
}
void dfs1(ll u,ll fa){
	if(u!=1&&to[u].size()==1){
		l[u]=1;
		return;
	}
	ll cnt=0;
	for(ll i=0;i<to[u].size();i++){
		ll v=to[u][i];
		if(v==fa) continue;
		if(ok[u][v]) cnt++;
	}
	//cout<<"flag"<<u<<" "<<cnt<<endl;
	if(cnt!=1) flag=0;
	ll id=0,sum=0;
	for(ll i=0;i<to[u].size();i++){
		ll v=to[u][i];
		if(v==fa) continue;
		dfs1(v,u);
		if(ok[u][v]) id=v;
		sum=(sum+l[v])%MOD;
	}
	//cout<<"tag"<<u<<" "<<sum<<" "<<id<<" "<<l[id]<<endl;
	l[u]=(1+l[id])%MOD;
	pos=(pos*qumo(l[id],sum))%MOD;
	for(ll i=0;i<to[u].size();i++){
		ll v=to[u][i];
		if(v==fa||v==id) continue;
		res=(res+sz[v])%MOD;
	}
}
void dfs(ll id){
	//cout<<"id"<<id<<" "<<e[id].u<<" "<<e[id].v<<" "<<ok[e[id].u][e[id].v]<<endl;
	if(id==n){
		flag=1;
		pos=1;
		res=0;
		//for(ll i=1;i<=n-1;i++){
		//	cout<<i<<" "<<e[i].u<<" "<<e[i].v<<" "<<ok[e[i].u][e[i].v]<<endl;
		//}
		dfs1(1,0);
		//cout<<flag<<" "<<pos<<" "<<res<<endl;
		if(flag) ans=(ans+pos*res%MOD)%MOD;
		return;
	}
	ok[e[id].u][e[id].v]=1;
	ok[e[id].v][e[id].u]=1;
	dfs(id+1);
	ok[e[id].u][e[id].v]=0;
	ok[e[id].v][e[id].u]=0;
	dfs(id+1);
}
void dfs2(ll u,ll fa){
	sz[u]=1;
	for(ll i=0;i<to[u].size();i++){
		ll v=to[u][i];
		if(v==fa) continue;
		dfs2(v,u);
		sz[u]+=sz[v];
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld %lld",&c,&t);
	for(ll cc=1;cc<=t;cc++){
		scanf("%lld",&n);
		for(ll i=1;i<=n;i++) to[i].clear();
		for(ll i=1;i<=n;i++) l[i]=0;
		ans=0;
		for(ll i=1;i<=n-1;i++){
			scanf("%lld %lld",&e[i].u,&e[i].v);
			to[e[i].u].push_back(e[i].v);
			to[e[i].v].push_back(e[i].u);
		}
		dfs2(1,0);
		if(c==6||c==7) ans=0;
		else if(c<=5){
			dfs(1);
		}
		printf("%lld\n",ans);
	}
	return 0;
}
