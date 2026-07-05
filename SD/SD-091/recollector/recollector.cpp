#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define pll pair<ll,ll>
#define pli pair<ll,int>
#define pil pair<int,ll>
#define ull unsigned long long
#define Ckmax(x,y) x=max((x),(y))
#define Ckmin(x,y) x=min((x),(y))
using namespace std;
const int N=5005;
const int IINF=0x3f3f3f3f;
const ll LINF=0x3f3f3f3f3f3f3f3fll;

inline void FileIO(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
}

template<typename Type>
inline void read(Type &res){
	Type x=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	res=x*f;
}

int TID,T,n;
int head[N],tot,siz[N];

struct Edge{
	int to,nxt;
}edge[N<<1];

void Add(int u,int v){
	edge[++tot]={v,head[u]};
	head[u]=tot;
}

const ll mod=998244353;
inline ll Mod(ll x){return (x>=mod)?(x-mod):(x);}
inline void Add(ll &x,ll y){x=Mod(x+y);}

ll f[N][N],g[N],h[N],inv[N],pre[N][N],suf[N][N],pc[N],sc[N];

ll Pow(ll x,ll y){
	ll res=1;
	while(y){
		if(y&1) res=res*x%mod;
		x=x*x%mod; y>>=1;
	}
	return res;
}

void Clear(){
	for(int i=1;i<=n;i++){
		head[i]=siz[i]=0;
	}
	tot=0;
}

void Print(ll x){
	for(ll i=1;i<=500000;i++)
		if(x*i%mod<=500000){
			printf("%lld/%lld ",x*i%mod,i);
			return;
		}
	printf("%lld",x);
}

void dfs(int x,int pr){
	siz[x]=1;
	vector<int> son;
	son.push_back(0);
	for(int i=head[x];i;i=edge[i].nxt){
		int y=edge[i].to;
		if(y==pr) continue;
		dfs(y,x);
		siz[x]+=siz[y];
		son.push_back(y);
	}
	for(int i=1;i<=siz[x];i++) f[x][i]=0;
	g[x]=0;
	if(siz[x]==1){
		f[x][1]=1;
		return;
	}
	int c=(signed)son.size();
	pre[0][0]=suf[c][0]=1,pc[0]=sc[c]=0;
	for(int i=1;i<c;i++){
		int y=son[i];
		pc[i]=pc[i-1]+siz[y];
		for(int j=0;j<=pc[i];j++) pre[i][j]=0;
		for(int j=0;j<=pc[i-1];j++)
			for(int k=1;k<=siz[y];k++)
				(pre[i][j+k]+=pre[i-1][j]*f[y][k])%=mod;
	}
	for(int i=c-1;i;i--){
		int y=son[i];
		sc[i]=sc[i+1]+siz[y];
		for(int j=0;j<=sc[i];j++) suf[i][j]=0;
		for(int j=0;j<=sc[i+1];j++)
			for(int k=1;k<=siz[y];k++)
				(suf[i][j+k]+=suf[i+1][j]*f[y][k])%=mod;
	}
//	printf("PC[%d]: ",x); for(int i=0;i<c;i++) printf("%d ",pc[i]); puts("");
//	printf("SC[%d]: ",x); for(int i=1;i<=c;i++) printf("%d ",sc[i]); puts("");
	for(int i=1;i<c;i++){
		int y=son[i];
		for(int j=0;j<=siz[x]-siz[y];j++) h[j]=0;
//		printf("Merge:\n");
//		printf("Pre: "); for(int j=0;j<=pc[i-1];j++) Print(pre[i-1][j]),putchar(' '); puts("");
//		printf("Suf£º"); for(int j=0;j<=sc[i+1];j++) Print(suf[i+1][j]),putchar(' '); puts(""); 
		for(int j=0;j<=pc[i-1];j++)
			for(int k=0;k<=sc[i+1];k++)
				(h[j+k]+=pre[i-1][j]*suf[i+1][k])%=mod;
//		for(int j=0;j<=pc[i-1]+sc[i+1];j++){
//			printf("H[%d,%d]=",y,j); Print(h[j]); puts("");
//		}
		for(int j=0;j<=siz[x]-siz[y];j++)
			for(int k=1;k<=siz[y];k++)
				(g[y]+=h[j]*f[y][k]%mod*k%mod*inv[k+j])%=mod;
		for(int j=1;j<=siz[y];j++) (f[x][j+1]+=f[y][j]*g[y])%=mod;
//		printf("G[%d]=",y); Print(g[y]); puts("");
	}
//	for(int i=1;i<=siz[x];i++){
//		if(!f[x][i]) continue;
//		printf("F[%d,%d]=",x,i); Print(f[x][i]); puts("");
//	}
}

void Solve(){
	read(n);
	Clear();
	for(int i=1;i<n;i++){
		int u,v;
		read(u),read(v);
		Add(u,v),Add(v,u);
	}
	for(int i=1;i<=n;i++) inv[i]=Pow(i,mod-2);
	dfs(1,0);
	ll ans=0;
	for(int i=2;i<=n;i++){
		(ans+=(1+mod-g[i])*siz[i])%=mod;
	}
	printf("%lld\n",ans);
}

signed main(){
	FileIO();
	read(TID),read(T);
	while(T--) Solve();
	return 0;
}

/*
0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4

609523566
*/
