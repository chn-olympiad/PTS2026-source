#include<bits/stdc++.h>
constexpr int rSiz=1<<21;
char rBuf[rSiz],*p1=rBuf,*p2=rBuf;
#define gc() (p1==p2&&(p2=(p1=rBuf)+fread(rBuf,1,rSiz,stdin),p1==p2)?EOF:*p1++)
template<class T>void rd(T&x){
	char ch=gc();
	for(;ch<'0'||ch>'9';ch=gc());
	for(x=0;ch>='0'&&ch<='9';ch=gc())
		x=(x<<1)+(x<<3)+(ch^48);
}
constexpr int _=5005,mod=998244353;
int pw(int x,int y=mod-2){
	for(int v=1;;y>>=1,x=1ll*x*x%mod){
		if(!y)return v;
		if(y&1)v=1ll*v*x%mod;
	}
}
void Add(int &x,int y){x+=y,x>=mod&&(x-=mod);}
void Dec(int &x,int y){x-=y,x<0&&(x+=mod);}
int n,inv[_];
std::basic_string<int>e[_];
int dfn[_],nfd[_],dfscnt;
int siz[_],dep[_],f[_][_],g[_],h[_],ans[_];
void Upd(int u,int v){
	Add(ans[dfn[u]],v);
	Dec(ans[dfn[u]+siz[u]],v);
}
void dfs1(int u,int fa){
	siz[u]=1;dep[u]=1;
	nfd[dfn[u]=++dfscnt]=u;
	if(fa&&e[u].size()==1u)return f[u][1]=1,void();
	for(int v:e[u])if(v^fa){
		dfs1(v,u);siz[u]+=siz[v];
		dep[u]=std::max(dep[u],dep[v]);
	}
	++dep[u];
	for(int v:e[u])if(v^fa){
		memset(g,0,sizeof g);g[0]=1;
		int cnt=0;
		for(int w:e[u])if(w^fa&&w^v){
			memset(h,0,sizeof h);
			for(int i=0;i<=cnt;++i){
				for(int j=1;j<=dep[w];++j){
					Add(h[i+j],1ll*g[i]*f[w][j]%mod);
				}
			}
			memcpy(g,h,sizeof h);
			cnt+=dep[w];
		}
		for(int i=1;i<=dep[v];++i){
			int val=0;
			for(int j=0;j<=cnt;++j){
				Add(val,1ll*g[j]*inv[i+j]%mod);
			}
			val=1ll*val*i%mod;
			// printf("%d %d %d %lld/6\n",u,v,i,6ll*val%mod);
			Add(f[u][i+1],1ll*f[v][i]*val%mod);
			Upd(v,1ll*f[v][i]*(mod+1-val)%mod);
		}
	}
	// for(int i=1;i<=dep[u];++i)printf("%d %d %lld/6\n",u,i,6ll*f[u][i]%mod);
}
void Diving1(){
	rd(n);dfscnt=0;
	for(int i=1;i<=n;++i)e[i].clear();
	for(int i=1,u,v;i<n;++i)rd(u),rd(v),e[u]+=v,e[v]+=u;
	memset(f,0,sizeof f);
	memset(ans,0,sizeof ans);
	dfs1(1,0);
	int sum=0;
	for(int i=1;i<=n;++i){
		Add(ans[i],ans[i-1]);
		Add(sum,ans[i]);
	}
	printf("%d\n",sum);
}
#define fio(x) freopen(x ".in","r",stdin);freopen(x ".out","w",stdout);
int main(){
	fio("recollector");
	for(int i=0;i<=5000;++i)inv[i]=pw(i);
	int C,T;rd(C),rd(T);
	for(;T;--T)Diving1();
}
/*
#include<bits/stdc++.h>
constexpr int rSiz=1<<21;
char rBuf[rSiz],*p1=rBuf,*p2=rBuf;
#define gc() (p1==p2&&(p2=(p1=rBuf)+fread(rBuf,1,rSiz,stdin),p1==p2)?EOF:*p1++)
template<class T>void rd(T&x){
	char ch=gc();
	for(;ch<'0'||ch>'9';ch=gc());
	for(x=0;ch>='0'&&ch<='9';ch=gc())
		x=(x<<1)+(x<<3)+(ch^48);
}
constexpr int _=5005,__=8205,mod=998244353;
int pw(int x,int y=mod-2){
	for(int v=1;;y>>=1,x=1ll*x*x%mod){
		if(!y)return v;
		if(y&1)v=1ll*v*x%mod;
	}
}
void Add(int &x,int y){x+=y,x>=mod&&(x-=mod);}
void Dec(int &x,int y){x-=y,x<0&&(x+=mod);}
int L,rev[__],W[__];
void NTT(int *f,bool o){
	for(int i=0;i<L;++i){
		rev[i]=rev[i>>1]>>1;
		if(i&1)rev[i]+=(L>>1);
		if(i<rev[i])std::swap(f[i],f[rev[i]]);
	}
	for(int k=1;k<L;k<<=1){
		int wd=pw(o?(mod+1)/3:3,(mod-1)/(k+k));
		for(int j=W[0]=1;j<k;++j)W[j]=1ll*W[j-1]*wd%mod;
		for(int i=0;i<L;i+=k+k)for(int j=0;j<k;++j){
			int x=f[i|j],y=1ll*f[i|j|k]*W[j]%mod;
			Add(f[i|j],y);
			Dec(x,y);f[i|j|k]=x;
		}
	}
	if(o)for(int i=0,j=pw(L);i<L;++i)f[i]=1ll*f[i]*j%mod;
}
int n,inv[__];
std::basic_string<int>e[_];
int dfn[_],nfd[_],dfscnt;
int siz[_],dep[_],r[_],f[_][_],p[_][__],g[__],q[__],h[_][__],ans[_];
void Upd(int u,int v){
	Add(ans[dfn[u]],v);
	Dec(ans[dfn[u]+siz[u]],v);
}
void dfs1(int u,int fa){
	siz[u]=1;dep[u]=1;
	nfd[dfn[u]=++dfscnt]=u;
	if(fa&&e[u].size()==1u)return f[u][1]=1,void();
	for(int v:e[u])if(v^fa){
		dfs1(v,u);siz[u]+=siz[v];
		dep[u]=std::max(dep[u],dep[v]);
	}
	++dep[u];
	// for(L=1;L<=siz[u];L<<=1);
	int lst=0;
	for(int i=(int)e[u].size()-1;~i;--i){
		int v=e[u][i];
		if(v==fa)continue;
		memset(p[v],0,sizeof p[v]);r[v]=lst;
		for(int j=0;j<=dep[v];++j)p[v][j]=f[v][j];
		NTT(p[v],0);
		for(int j=0;j<L;++j)h[v][j]=1ll*h[lst][j]*p[v][j]%mod;
		lst=v;
	}
	for(int i=0;i<L;++i)g[i]=1;
	for(int v:e[u])if(v^fa){
		for(int i=0;i<L;++i)q[i]=1ll*g[i]*h[r[v]][i]%mod*inv[i]%mod;
		NTT(q,1);
		// for(int i=0;i<L;++i)if(q[i])printf("%d %d %d\n",v,i,q[i]);
		for(int i=1;i<=dep[v];++i){
			int val=1ll*q[n-i]*i%mod;
			// if(f[v][i])printf("%d %d %d %d\n",v,i,f[v][i],val);
			Add(f[u][i+1],1ll*f[v][i]*val%mod);
			Upd(v,1ll*f[v][i]*(mod+1-val)%mod);
		}
		for(int i=0;i<L;++i)g[i]=1ll*g[i]*p[v][i]%mod;
	}
	// for(int i=1;i<=dep[u];++i)if(f[u][i])printf("%d %d %d\n",u,i,f[u][i]);
}
void Diving1(){
	rd(n);dfscnt=0;
	for(int i=1;i<=n;++i)e[i].clear();
	for(int i=1,u,v;i<n;++i)rd(u),rd(v),e[u]+=v,e[v]+=u;
	memset(f,0,sizeof f);
	memset(ans,0,sizeof ans);
	for(L=1;L<=n;L<<=1);
	for(int i=0;i<L;++i)h[0][i]=1;
	for(int i=0;i<=n;++i)inv[n-i]=pw(i);
	for(int i=n+1;i<L;++i)inv[i]=0;
	NTT(inv,0);
	dfs1(1,0);
	int sum=0;
	for(int i=1;i<=n;++i){
		Add(ans[i],ans[i-1]);
		Add(sum,ans[i]);
	}
	printf("%d\n",sum);
}
#define fio(x) freopen(x ".in","r",stdin);freopen(x ".out","w",stdout);
int main(){
	// fio("recollector");
	int C,T;rd(C),rd(T);
	for(;T;--T)Diving1();
}

//n^2 log n 10s ???
*/