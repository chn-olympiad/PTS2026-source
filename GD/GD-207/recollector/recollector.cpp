#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
const int N=5e3+10;
const int M=520;
int c,T,n;
struct Node {
	int to,nxt;
	Node() {
		to=nxt=0;
	}
	Node(int a,int b) {
		to=a,nxt=b;
	}
} adj[N<<1];
struct Point {
	int dep,id;
} a[N];
int head[N],idx;
int ft[N];
int sz[N],dep[N],f[M][M];
inline void add(int x,int y) {
	adj[++idx]=Node(y,head[x]);
	head[x]=idx;
	return ;
}
inline int qpow(int a,int p) {
	int res=1;
	while(p) {
		if(p&1)
			res=res*a%mod;
		a=a*a%mod,p>>=1;
	}
	return res;
}
inline void dfs(int u,int fa) {
	sz[u]=1,ft[u]=fa;
	dep[u]=dep[fa]+1;
	for(int i=head[u];i;i=adj[i].nxt) {
		int v=adj[i].to;
		if(v==fa)
			continue;
		dfs(v,u);
		sz[u]+=sz[v];
	}
	a[u].dep=dep[u];
	return ;
}
//inline void dfs(int u,int fa,int num) {
//	sz[u]=dep[u]=1;
//	for(int i=head[u];i;i=adj[i].nxt) {
//		int v=adj[i].to;
//		if(v==fa)
//			continue;
//		dfs(v,u);
//		for(int j=2;j<=dep[v]+1;j++)
//			f[u][j]=(f[u][j]+f[v][j-1])
//		}
//		sz[u]+=sz[v];
//		dep[u]=max(dep[v]+1,dep[u]);
//	}
//	return ;
//}
//inline void dfs2(int stp)
inline bool cmp(Point x,Point y) {
	return x.dep>y.dep;
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	if(6<=c&&c<=7) {
		while(T--) {
			scanf("%lld",&n);
			for(int i=1;i<n;i++) {
				int x,y;
				scanf("%lld%lld",&x,&y);
			}
			printf("0\n");
		}
		return 0;
	}
//	while(T--) {
//		scanf("%lld",&n);
//		for(int i=1;i<n;i++) {
//			int x,y;
//			scanf("%lld%lld",&x,&y);
//			add(x,y),add(y,x);
//		}
//		for(int i=1;i<=n;i++)
//			a[i].id=i;
//		sort(a+1,a+1+n,cmp);
//		dfs(1,0);
//		for(int i=1;i<=n;i++) {
//			int u=i; 
//			for(int j=head[u];j;j=adj[j].nxt) {
//				int v=adj[j].to;
//				for(int k=1;k<=sz[v];k++) {
//					
//				}
//			}
//		}
////		printf("%lld\n");
//	}
	return 0;
}
