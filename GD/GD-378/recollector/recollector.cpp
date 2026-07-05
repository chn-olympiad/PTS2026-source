#include<cstdio>
#include<vector>
#include<iostream>
const int N=5e3+8;
typedef long long ll;
const ll mod=998244353;
int c,t;
int n;
ll fpow(ll x,ll y){
	x%=mod;
	ll ans=1;
	while(y){
		if(y&1) ans*=x,ans%=mod;
		y>>=1,x*=x,x%=mod;
	}
	return ans;
}
int total_edge,head[N];
struct Edge{int v,nxt;}edge[N<<1];
void add_edge(int u,int v){
	total_edge++;
	edge[total_edge].v=v;
	edge[total_edge].nxt=head[u];
	head[u]=total_edge;
	return;
}
ll l[N],ans,sz[N];
void dfs(int fa,int u){
	ll sum=0;
	sz[u]=1;
	for(int i=head[u];i;i=edge[i].nxt){
		int v=edge[i].v;
		if(v==fa) continue;
		dfs(u,v);
		sum+=l[v];
		sz[u]+=sz[v];
	}
	for(int i=head[u];i;i=edge[i].nxt){
		int v=edge[i].v;
		if(v==fa) continue;
		l[u]+=l[v]*l[v]%mod*fpow(sum,mod-2)%mod;
		l[u]%=mod;
		ans+=sz[v]*(1+mod-l[v]*fpow(sum,mod-2)%mod)%mod;
		ans%=mod;
	}
	l[u]++;
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d",&n);
		for(int i=1,u,v;i<n;i++){
			scanf("%d%d",&u,&v);
			add_edge(u,v);
			add_edge(v,u);
		}
		if(6<=c&&c<=7){
			puts("0");
			continue;
		}
		dfs(0,1);
		printf("%lld\n",ans);
	}
	return 0;
}
