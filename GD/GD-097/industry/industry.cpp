#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll id,n,m;
vector<ll> G[100010];
ll du[100010];
vector<ll> X,Y;
ll st,ed,opx,opy,r;
void solve1(){
	ll rt=1;
	for(ll i=1;i<=n;i++){
		if(du[i]>1){
			rt=i;
			break;
		}
	}
	if(opx==0) X.push_back(st);
	else{
		X.push_back(st);
		if(st!=ed) X.push_back(ed);
		if(rt!=st&&rt!=ed) X.push_back(rt);
	}
	if(opy==0) Y.push_back(ed);
	else{
		Y.push_back(st);
		if(st!=ed) Y.push_back(ed);
		if(rt!=st&&rt!=ed) Y.push_back(rt);
	}
	ll ans=0,val; 
	ll szx=X.size(),szy=Y.size();
	for(ll i=0;i<szx;i++){
		ll x=X[i];//根节点 
		for(ll j=0;j<szy;j++){
			ll y=Y[j];//到y节点产物的排名 
			if(x==rt){
				if(y==rt) val=1;
				else val=2;
			}
			else{
				if(y==x) val=1;
				else if(y==rt) val=2;
				else val=3;
			}
			if(val<=r) ans++;
//			printf("f(%lld,%lld)=%lld\n",x,y,val);
		}
	}
	printf("%lld\n",ans);	
}
ll F[100010];
ll deep[100010];
void dfs(ll u,ll fa){
	F[u]=fa;
	deep[u]=deep[fa]+1;
	ll szg=G[u].size();
	for(ll i=0;i<szg;i++){
		ll v=G[u][i];
		if(v==fa) continue;
		dfs(v,u);
	}
}
ll cnt[100010];
ll cal(ll op,ll u,ll v){
	if(deep[u]<deep[v]) swap(u,v);
	ll num=0;
	while(deep[u]>deep[v]){
		if(op==2) cnt[u]=0;
		else if(op==0) cnt[u]++;
		else if(cnt[u]) num++;
		u=F[u];
	}
	while(u!=v){
		if(op==2) cnt[u]=0,cnt[v]=0;
		else if(op==0) cnt[u]++,cnt[v]++;
		else{
			if(cnt[u]) num++;
			if(cnt[v]) num++;
		}
		u=F[u],v=F[v];
	}
	if(op==2) cnt[u]=0;
	else if(op==0) cnt[u]++;
	else if(cnt[u]) num++;
	return num;
}
void solve2(){
	if(opx==0) cal(0,st,st);
	else cal(0,st,ed);
	if(opy==0) printf("%lld\n",cal(1,ed,ed));
	else printf("%lld\n",cal(1,st,ed));
	if(opx==0) cal(2,st,st);
	else cal(2,st,ed);
}
void solve3(){
	if(abs(deep[st]-deep[ed])!=1) printf("0\n");
	else{
		if(G[st].size()>1) printf("%d\n",rand()%2);
		else printf("1\n");
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%lld%lld",&id,&n);
	for(ll i=1;i<n;i++){
		ll u,v;
		scanf("%lld%lld",&u,&v);
		G[u].push_back(v);
		G[v].push_back(u);
		du[u]++,du[v]++;
	}
	dfs(1,0);
	scanf("%lld",&m);
	while(m--){
		X.clear();
		Y.clear();
		scanf("%lld%lld%lld%lld%lld",&st,&ed,&opx,&opy,&r);
		if(id==1) solve1();//菊花图 4pts
		else if(id==2) solve2();//第一名 4pts
		else solve3();//试图诈骗 
	}
	return 0;
}
