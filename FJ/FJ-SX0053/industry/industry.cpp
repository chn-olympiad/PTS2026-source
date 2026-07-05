#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+10;
const int M=5e3+10;
struct edge{
	int ed,nxt;
}b[N<<1];
struct node{
	int id,v;
};
int id,n,q,nbs[N],tot,sum[N],f[M][M];
inline ll read(){
    ll x=0;
    int f=1;
    char ch=getchar();
    while(ch<'0' || ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0' && ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    return x*f;
}
inline void addedge(int x,int y){
	b[++tot]={y,nbs[x]}; nbs[x]=tot;
}
inline void dfs(int u,int fa){
	sum[u]=1;
	for(int x=nbs[u];x;x=b[x].nxt){
		int v=b[x].ed;
		if(v==fa) continue;
		dfs(v,u);
		sum[u]+=sum[v];
	}
}
inline bool cmp(node x,node y){
	return x.v>y.v;
}
inline void solve(int s){
	memset(sum,0,sizeof sum);
	dfs(s,0);
	node p[N];
	p[0]={0,0};
	for(int i=1;i<=n;i++) p[i]={i,sum[i]};
	sort(p+1,p+n+1,cmp);
	for(int i=1;i<=n;i++)
		if(p[i].v==p[i-1].v) f[s][p[i].id]=f[s][p[i-1].id];
		else f[s][p[i].id]=f[s][p[i-1].id]+1;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
    id=read(),n=read();
    for(int i=1,x,y;i<n;i++) x=read(),y=read(),addedge(x,y),addedge(y,x);
    for(int i=1;i<=n;i++) solve(i);
    q=read();
    while(q--){
		int s,t,ox,oy,r;
		s=read(),t=read(),ox=read(),oy=read(),r=read();
		if(!ox && !oy){
			if(f[s][t]<=r) printf("1\n");
			else printf("0\n");
		}else{
			printf("%d\n",r);
		}
	}
    return 0;
}
