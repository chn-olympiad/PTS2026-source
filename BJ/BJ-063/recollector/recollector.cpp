#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;
typedef long long LL;
const int N=5010,M=10010,mod=998244353;
int to[M],ne[M],h[N],idx;
int f[N][N],flen[N];
int sz[N];
int res;
int son[N],p[2][N][N],len[2][N];
inline void add(int a,int b){
	to[idx]=b,ne[idx]=h[a],h[a]=idx++;
}
inline int qmi(int a,int b){
	if(b==-1)
		b=mod-2;
	int res=1;
	while(b){
		if(b&1)
			res=(LL)res*a%mod;
		a=(LL)a*a%mod;
		b>>=1;
	}
	return res;
}
inline void init(){
	memset(h,-1,sizeof h);
	memset(f,0,sizeof f);
	memset(flen,0,sizeof flen);
	idx=res=0;
}
void get_sz(int u,int from){
	sz[u]=1;
	for(int i=h[u];~i;i=ne[i]){
		int v=to[i];
		if(v==from)
			continue;
		get_sz(v,u);
		sz[u]+=sz[v];
	}
}
void dfs(int u,int from){
	for(int i=h[u];~i;i=ne[i]){
		int v=to[i];
		if(v==from)
			continue;
		dfs(v,u);
	}
	int tot=0;
	for(int i=h[u];~i;i=ne[i]){
		int v=to[i];
		if(v==from)
			continue;
		son[++tot]=v;
	}
	if(!tot){
		f[u][1]=1;
		flen[u]=1;
		return;
	}
	p[0][0][0]=p[1][tot+1][0]=1;
	len[0][0]=len[1][tot+1]=0;
	for(int i=1;i<=tot;++i){
		len[0][i]=len[0][i-1]+flen[son[i]];
		for(int j=0;j<=len[0][i];++j)
			p[0][i][j]=0;
		for(int a1=0;a1<=len[0][i-1];++a1)
			for(int a2=1;a2<=flen[son[i]];++a2)
				p[0][i][a1+a2]=(p[0][i][a1+a2]+(LL)p[0][i-1][a1]*f[son[i]][a2]%mod)%mod;
	}
	for(int i=tot;i;--i){
		len[1][i]=len[1][i+1]+flen[son[i]];
		for(int j=0;j<=len[1][i];++j)
			p[1][i][j]=0;
		for(int a1=0;a1<=len[1][i+1];++a1)
			for(int a2=1;a2<=flen[son[i]];++a2)
				p[1][i][a1+a2]=(p[1][i][a1+a2]+(LL)p[1][i+1][a1]*f[son[i]][a2]%mod)%mod;
	}
	static int np[N];
	for(int k=1;k<=tot;++k){
		int v=son[k];
		flen[u]=max(flen[u],flen[v]+1);
		int nlen=len[0][k-1]+len[1][k+1];
		for(int i=0;i<=nlen;++i)
			np[i]=0;
		for(int i=0;i<=len[0][k-1];++i)
			for(int j=0;j<=len[1][k+1];++j)
				np[i+j]=(np[i+j]+(LL)p[0][k-1][i]*p[1][k+1][j]%mod)%mod;
		for(int i=1;i<=flen[v];++i)
			for(int j=0;j<=nlen;++j){
				int d=qmi(i+j,-1);
				int p=(LL)f[v][i]*np[j]%mod;
				p=(LL)p*i%mod*d%mod;
				res=(res+(LL)p*(sz[u]-sz[v]-1)%mod)%mod;
				f[u][i+1]=(f[u][i+1]+p)%mod;
			}
	}
}
inline int get(int a,int b){
	return (LL)a*qmi(b,-1)%mod;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,T;
	scanf("%d%d",&C,&T);
	while(T--){
		init();
		int n;
		scanf("%d",&n);
		for(int i=1;i<n;++i){
			int a,b;
			scanf("%d%d",&a,&b);
			add(a,b);
			add(b,a);
		}
		get_sz(1,0);
		dfs(1,0);
		printf("%d\n",res);
	}
	return 0;
}