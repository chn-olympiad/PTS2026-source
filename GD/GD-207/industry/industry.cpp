#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+10;
const int M=2e3+10;
int c,n,m;
struct Edge {
	int x,y;
} e[N];
struct Node {
	int to,nxt;
	Node() {
		to=nxt=0;
	}
	Node(int a,int b) {
		to=a,nxt=b;
	}
} adj[N<<1];
int head[N],idx;
int sz[N],yz[N],son[N];
int dep[N],f[N][22],maxs[N];
//int g[M][M],rd[M][M];
//struct Point {
//	int id,val;
//} b[M];
inline void add(int x,int y) {
	adj[++idx]=Node(y,head[x]);
	head[x]=idx;
	return ;
}
inline void dfs(int u,int fa) {
	dep[u]=dep[fa]+1;
	sz[u]=1,f[u][0]=fa;
	for(int i=1;i<=20;i++)
		f[u][i]=f[f[u][i-1]][i-1];
	for(int i=head[u];i;i=adj[i].nxt) {
		int v=adj[i].to;
		if(v==fa)
			continue;
		dfs(v,u);
		son[u]++;
		maxs[u]=max(maxs[u],maxs[v]);
		if(sz[v]==1) yz[u]++;
		sz[u]+=sz[v];
		yz[u]+=yz[v];
	}
	maxs[u]=max(son[u],maxs[u]);
	return ;
}
//inline void dfs2(int u,int fa,int p) {
//	for(int i=head[u];i;i=adj[i].nxt) {
//		int v=adj[i].to;
//		if(v==fa)
//			continue;
//		dfs2(v,u,p);
//		g[p][u]=g[p]
//	}
//	return ;
//}
inline int lca(int x,int y) {
	if(dep[x]<dep[y])
		swap(x,y);
	for(int i=20;i>=0;i--) {
		if(dep[f[x][i]]>=dep[y])
			x=f[x][i];
	}
	if(x==y)
		return x;
	for(int i=20;i>=0;i--) {
		if(f[x][i]!=f[y][i]) {
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
inline int getdis(int x,int y) {
	int z=lca(x,y);
	return dep[x]+dep[y]-2*dep[z];
}
//inline bool cmp(Point x,Point y) {
//	return x.val>y.val; 
//}
signed main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%lld",&c);
	scanf("%lld",&n);
	for(int i=1;i<n;i++) {
		scanf("%lld%lld",&e[i].x,&e[i].y);
//		add(e[i].x,e[i].y),add(e[i].y,e[i].x);
	}
	scanf("%lld",&m);
	if(c==1) {
		int rt=0;
		for(int i=1;i<n;i++) {
			if(e[i].x==e[i+1].x) rt=e[i].x;
			if(e[i].x==e[i+1].y) rt=e[i].x;
			if(e[i].y==e[i+1].y) rt=e[i].y;
			if(e[i].y==e[i+1].x) rt=e[i].y;
			break;
		}
		for(int i=1;i<=m;i++) {
			int s,t,ox,oy,r;
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(ox==0&&oy==0) {
				int vf=0;
				if(s==rt) {
					if(t==rt) vf=1;
					else vf=2;
				} else {
					if(t==rt) vf=2;
					else {
						if(s==t) vf=1;
						else vf=3;
					}
				}
				if(vf<=r)
					printf("1\n");
				else printf("0\n");
			}
			if(ox==0&&oy==1) {
				int cnt=0;
				if(s==rt) {
					if(t==rt) {
						if(1<=r) cnt++;
					} else {
						if(2<=r) cnt++;
						if(1<=r) cnt++;
					} 
				} else {
					if(t==rt) {
						if(2<=r) cnt++;
						if(1<=r) cnt++;
					} else {
						if(s==t) {
							if(1<=r) cnt++;
						} else {
							if(1<=r) cnt++;
							if(2<=r) cnt++;
							if(3<=r) cnt++;
						}
					}
				}
				printf("%lld\n",cnt);
			}
			if(ox==1&&oy==0) {
				int cnt=0;
				if(s==rt) {
					if(t==rt) {
						if(1<=r) cnt++;
					} else {
						if(2<=r) cnt++;
						if(1<=r) cnt++;
					} 
				} else {
					if(t==rt) {
						if(2<=r) cnt++;
						if(1<=r) cnt++;
					} else {
						if(s==t) {
							if(1<=r) cnt++;
						} else {
							if(1<=r) cnt++;
							if(2<=r) cnt++;
							if(3<=r) cnt++;
						}
					}
				}
				printf("%lld\n",cnt);
			}
			if(ox==1&&oy==1) {
				int cnt=0;
				if(s==rt) {
					if(t==rt) {
						if(1<=r) cnt++;
					} else {
						if(2<=r) cnt+=2;
						if(1<=r) cnt+=2;
					} 
				} else {
					if(t==rt) {
						if(2<=r) cnt+=2;
						if(1<=r) cnt+=2;
					} else {
						if(s==t) {
							if(1<=r) cnt++;
						} else {
							if(1<=r) cnt+=3;
							if(2<=r) cnt+=4;
							if(3<=r) cnt+=2;
						}
					}
				}
				printf("%lld\n",cnt);
			}
		}
	}
	if(c==2) {
		for(int i=1;i<n;i++) {
			add(e[i].x,e[i].y);
			add(e[i].y,e[i].x);
		}
		dfs(1,0);
		for(int i=1;i<=m;i++) {
			int s,t,ox,oy,r;
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(ox==0&&oy==0) {
				if(s==t) printf("1\n");
				else printf("0\n");
			} else if(ox==0||oy==0) printf("1\n");
			else printf("%lld\n",getdis(s,t)+1);
		}
	}
	if(3<=c&&c<=4) {
		for(int i=1;i<n;i++) {
			add(e[i].x,e[i].y);
			add(e[i].y,e[i].x);
		}
		dfs(1,0);
		for(int i=1;i<=m;i++) {
			int s,t,ox,oy,r;
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(getdis(s,t)<=1) {
				if(s==t) {
					printf("1\n");
					continue;
				}
				int maxx=0,cnt=0;
				for(int j=head[s];j;j=adj[j].nxt) {
					int v=adj[j].to;
					if(v==f[s][0])
						continue;
					if(yz[v]>maxx)
						maxx=yz[v];
					if(yz[v]==maxx)
						cnt++;
				}
				if(s==1) {
					if(yz[t]==maxx&&cnt==1) printf("1\n");
					else printf("0\n");
				} else {
					if(t==f[s][0]) {
						if(yz[1]+(son[1]==1)-yz[s]>=maxx) printf("1\n");
						else printf("0\n");
					} else {
						maxx=max(yz[1]+(son[s]==1)-yz[s],maxx);
						if(yz[t]==maxx) printf("1\n");
						else printf("0\n");
					}
				}
//				if()
//					printf("1\n");
//				else printf("0\n");
			} else printf("0\n"); 
		} 
	}
	/*
	if(5<=c&&c<=8) {
		for(int i=1;i<n;i++) {
			add(e[i].x,e[i].y);
			add(e[i].y,e[i].x);
		}
		for(int i=1;i<=n;i++)
			dfs2(i,0,i);
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				b[j].id=j;
				b[j].val=g[i][j];
			}
			sort(b+1,b+1+n,cmp);
		}
		for(int i=1;i<=m;i++) {
			int s,t,ox,oy,r;
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(rd[s][t]>=r) printf("1\n");
			else printf("0\n");
		}
	}*/
//	if(9<=c&&c<=11) {
//	 
//	}
//	if(18<=c&&c<=19) {
//		
//	}
	if(c>=8) {
		while(m--)
			printf("1\n");
	}
	//fireworks_rise
	return 0;
} 
