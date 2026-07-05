#include <iostream>
#include <algorithm>
#include <cstdio>
#include <cstring>
#define ll long long
using namespace std;
inline int read(){
    int k=0,f=1;
    char c=getchar();
    for(;!isdigit(c);c=getchar())if(c=='-')f=-1;
    for(;isdigit(c);c=getchar())k=(k<<3)+(k<<1)+c-'0';
    return k*f;
}
inline void write(ll x){
    if(!x)return (void)puts("0");
    if(x<0)putchar('-'),x=-x;
    char c[25];int l=0;
    while(x)c[++l]=x%10+'0',x/=10;
    for(int i=l;i;i--)putchar(c[i]);
    puts("");
}
const int N=5003,mod=998244353;
int cid,T,n,eid,p[N],siz[N];
ll E[N];
struct edge{
	int u,v,nxt;
	ll len;
}e[N<<1];
void add(int u,int v){
	e[eid].u=u,e[eid].v=v;
	e[eid].nxt=p[u],p[u]=eid++;
}
ll qpow(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1)ans=(ans*a)%mod;
		b>>=1;
		a=(a*a)%mod;
	}
	return ans;
}
void dfs(int u,int fa){
	siz[u]=E[u]=1;
	ll sig=0;
	for(int i=p[u];~i;i=e[i].nxt){
		int v=e[i].v;
		if(v==fa)continue;
		dfs(v,u);
		siz[u]+=siz[v];
		sig=(sig+E[v])%mod;
	}
	sig=qpow(sig,mod-2);
	for(int i=p[u];~i;i=e[i].nxt){
		int v=e[i].v;
		if(v==fa)continue;
		e[i].len=(sig*E[v])%mod;
		E[u]=(E[u]+E[v]*e[i].len%mod)%mod;
	}
}
ll ans;
void calc(int u,int fa){
	//cout<<u<<' '<<siz[u]<<' '<<E[u]<<'\n';
	for(int i=p[u];~i;i=e[i].nxt){
		int v=e[i].v;
		if(v==fa)continue;
		calc(v,u);
		//cout<<u<<' '<<v<<' '<<e[i].len<<'\n';
		ans=(ans+siz[v]*(mod+1-e[i].len)%mod)%mod;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	//cout<<(117*qpow(20,mod-2))%mod<<'\n';
	cid=read(),T=read();
	while(T--){
		memset(p,-1,sizeof p);eid=0;
		n=read();
		for(int i=1;i<n;i++){
			int u=read(),v=read();
			add(u,v),add(v,u);
		}
		dfs(1,0);
		calc(1,0);
		write(ans);
	}
	return 0;
}
