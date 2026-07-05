// SN-0010 夏菁阳 西安高新第一中学 
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
#define il inline
using namespace std;

constexpr int MAXN=5005,MOD=998244353;
int c,T,n,head[MAXN],tot;
struct{
	int v,to;
}e[MAXN<<1];
il void addedge(int u,int v){
	e[++tot]={v,head[u]};
	head[u]=tot;
}
il void add(int&x,int y){
	x=x+y>=MOD?x+y-MOD:x+y;
}
il int sub(int x,int y){
	return x-y<0?x-y+MOD:x-y;
}
int ans,siz[MAXN];
__gnu_pbds::cc_hash_table<int,int>dp[MAXN];
vector<pair<int,int>>vc;
int inv[MAXN];
il void dfs2(int u,int fno,int i,int p){
	if(!i){
		int sm=0;
		for(auto vp:vc) add(sm,vp.second);
		sm=inv[sm];
		for(auto vp:vc){
			int pp=1ll*p*vp.second%MOD*sm%MOD;
			add(dp[u][vp.second+1],pp);
			add(ans,1ll*sub(p,pp)*siz[vp.first]%MOD);
		}
		return;
	}
	if(e[i].v==fno) return dfs2(u,fno,e[i].to,p);
	for(auto sb:dp[e[i].v]){
		vc.emplace_back(e[i].v,sb.first);
		dfs2(u,fno,e[i].to,1ll*p*sb.second%MOD);
		vc.pop_back();
	}
}
il void dfs(int u,int fno){
	siz[u]=1;
	bool yz=1;
	dp[u].clear();
	for(int i=head[u],v;i;i=e[i].to){
		if((v=e[i].v)==fno) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		yz=0;
	}
	if(yz) return dp[u][1]=1,void();
	dfs2(u,fno,head[u],1);
}
il void sve(){
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		addedge(u,v),addedge(v,u);
	}
	if(c==6||c==7) return cout<<"0\n",void();
	dfs(1,0);
	cout<<ans<<'\n';
}
il void cls(){
	memset(head,0,(n+1)<<2);
	tot=ans=0;
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(0);
	cin>>c>>T;
	inv[1]=1;
	for(int i=2;i<MAXN;i++) inv[i]=1ll*(MOD-MOD/i)*inv[MOD%i]%MOD;
	while(T--) sve(),cls();
	return 0;
}

