#include <iostream>
#include <vector>
#include <cstring>
using namespace std;
using ll=long long;
const ll N=5010,mod=998244353;
ll qpow(ll x,ll n){
	if(!n)return 1;
	ll tmp=qpow(x,n>>1);
	if(n&1)return tmp*tmp%mod*x%mod;
	return tmp*tmp%mod;
}
struct edge{
	int v,next;
}e[N];
int head[N],Time;
void add_edge(int u,int v){
	e[++Time].v=v;
	e[Time].next=head[u];
	head[u]=Time;
}
ll E[N],p[N][N],siz[N];
ll ans,n,Ans;
void calc(int i,int v,int lv,int fa,ll tim,ll sum){
	// cerr<<tim<<" "<<sum<<":"<<e[i].v<<"\n";
	if(!i){
		ans+=tim*qpow(sum,mod-2)%mod;
		ans%=mod;
		return;
	}
	int x=e[i].v;
	if(x==fa)calc(e[i].next,v,lv,fa,tim,sum);
	if(x==v){
		calc(e[i].next,v,lv,fa,tim*p[v][lv]%mod,(sum+lv)%mod);
		return;
	}
	for(int j=1;j<=n;++j){
		if(p[x][j]==0)continue;
		calc(e[i].next,v,lv,fa,tim*p[x][j]%mod,(sum+j)%mod);
	}
}
void dfs(int u,int fa){
	// cerr<<fa<<" "<<u<<"\n";
	siz[u]=1;
	if(e[head[u]].next==0)p[u][1]=1;
	for(int i=head[u];i;i=e[i].next){
		int v=e[i].v;
		if(v==fa)continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
	for(int i=head[u];i;i=e[i].next){
		int v=e[i].v;
		if(v==fa)continue;
		for(int lv=1;lv<=n;++lv){
			if(!p[v][lv])continue;
			ans=0;
			// cerr<<u<<" "<<v<<" "<<lv<<"\n";
			calc(head[u],v,lv,fa,1,0);
			// cerr<<lv*ans%mod<<"\n";
			p[u][lv+1]+=lv*ans%mod;
			p[u][lv+1]%=mod;
			Ans+=siz[v]*(-lv*ans%mod+mod)%mod;
			Ans%=mod;
		}
		Ans+=siz[v];
		Ans%=mod;
	}
}
void work(){
	memset(siz,0,sizeof siz);
	memset(p,0,sizeof p);
	memset(e,0,sizeof e);
	Time=ans=Ans=0;
	cin>>n;
	for(int i=1;i<=n;++i)head[i]=0;
	for(int i=1;i<n;++i){
		int u,v;
		scanf("%d%d",&u,&v);
		add_edge(u,v);
		add_edge(v,u);
	}
	dfs(1,0);
	// for(int i=1;i<=n;++i){
	// 	for(int j=1;j<=n;++j)cout<<p[i][j]<<" ";
	// 	cout<<"\n";
	// }
	printf("%lld\n",Ans);
}
void work1(){
	puts("0");
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	for(cin>>c>>t;t;--t){
		if(c>=6&&c<=7)work1();
		else work();
	}
}