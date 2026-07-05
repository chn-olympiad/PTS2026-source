#include<bits/stdc++.h>

//#define DBG

#ifdef DBG
#define dbg(...) fprintf(stderr,__VA_ARGS__)
#else
#define dbg(...) void()
#endif

#define il inline __attribute((always_inline))

using u32=unsigned int;
using i64=long long;
using u64=unsigned long long;

template<typename T=int>
il T read(){
	T x=0;char c=getchar(),f=0;
	while(c<'0'||'9'<c) f=(c=='-'),c=getchar();
	while('0'<=c&&c<='9') x=x*10+(c&15),c=getchar();
	return f?-x:x;
}

template<typename T>
void print(T x){
	if(x<0) putchar('-'),x=-x;
	if(x>=10) print(x/10),x%=10;
	putchar(x|'0');
}

int subid;

const u32 mod=998244353;
const int N=5010;

std::vector<int> e[N];

int ht[N],siz[N];
u32 dp[N][N];
u32 val[N],nw[N],iv[N];

u32 qpow(u32 b,u32 e=mod-2){
	u32 r=1;
	while(e){
		if(e&1) r=(u64)r*b%mod;
		b=(u64)b*b%mod,e>>=1;
	}
	return r;
}

u32 res;

void dfs(int u,int p){
	
	int i,j,h=0,son=0,st;
	siz[u]=0;
	ht[u]=1;
	for(auto v:e[u]) if(v!=p) dfs(v,u),++son,siz[u]+=siz[v],ht[u]=std::max(ht[u],ht[v]+1);	
 
	val[0]=1;
	for(auto v:e[u]) if(v!=p){
		for(i=0;i<=h+ht[v];++i) nw[i]=0;
		for(i=0;i<=h;++i) for(j=0;j<=ht[v];++j){
			nw[i+j]=(nw[i+j]+(u64)val[i]*dp[v][j])%mod;
		}
		h+=ht[v];
		for(i=0;i<=h;++i) val[i]=nw[i];
	}
	
	for(i=0;i<=ht[i];++i) dp[u][i]=0;
	
	for(auto v:e[u]) if(v!=p){
		for(st=0;st<ht[v]&&!dp[v][st];++st);
		u32 inv=qpow(dp[v][st]);
		for(i=0;i<=h-ht[v];++i){
			nw[i]=val[i+st];
			for(j=std::max(0,i+st-ht[v]);j<i;++j) nw[i]=(nw[i]+(u64)(mod-nw[j])*dp[v][i-j+st])%mod;
			nw[i]=(u64)nw[i]*inv%mod;
		}
//		dbg("%d -> %d  st:%d\n",u,v,st);
//		for(i=0;i<=h-ht[v];++i) dbg("%d ",nw[i]);
//		dbg("\n");
		for(i=0;i<=h-ht[v];++i) for(j=0;j<=ht[v];++j){
			u32 now=(u64)nw[i]*dp[v][j]%mod*j%mod*iv[i+j]%mod;
			(dp[u][j+1]+=now)%=mod;
			res=(u64(siz[u]-siz[v])*now+res)%mod;
//			dbg("!%d %d %d\n",i,j,now);
		}
		
		
	}
	
	if(son==0) dp[u][1]=1;
	siz[u]+=1;
	
//	dbg("u:%d ht:%d\n",u,ht[u]);
//	for(i=0;i<=ht[u];++i) dbg("%d ",dp[u][i]);
//	dbg("\n");
//	for(i=0;i<=h;++i) dbg("%d ",val[i]);
//	dbg("\n");
	
	
	for(i=0;i<=h;++i) val[i]=0;
	
}

void solve(){
	int i,u,v;
	int n=read();
	for(i=1;i<n;++i){
		u=read();v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	
	res=0;
	dfs(1,0);
	
	print(res),putchar('\n');
	
	for(i=1;i<=n;++i) e[i].clear();
	
	memset(dp,0,sizeof(dp));
	memset(ht,0,sizeof(ht));
	memset(siz,0,sizeof(siz));
	
}


int main(){
#ifndef ZIGAO
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
#endif
	
	subid=read();
	int T=read(),i;
	for(i=1;i<N;++i) iv[i]=qpow(i);
	while(T--) solve();
	
//	dbg("\n%lf\n",1.0*clock()/CLOCKS_PER_SEC);
	
	return 0;
}