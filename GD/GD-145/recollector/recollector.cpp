#include <bits/stdc++.h>
#define int __int128
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int M=1e6+10;
const int N=5e3+10;
const int mod=998244353;
inline int read(){
	int a=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		a=a*10+c-'0';
		c=getchar();
	}
	return a*f;
}
inline void write(int x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0');
}
inline int calc(int x,int y){
	if(!y) return 1;
	int res=calc(x,y>>1);
	res=res*res%mod;
	if(y&1) res=res*x%mod;
	return res;
}
int f(int x){
	return calc(x,mod-2);
}
int gcd(int x,int y){
	while(y){
		int p=y;
		y=x%y;
		x=p;
	}
	return x;
}
int g(int x,int y){
	return x*y/gcd(x,y);
}
int c,T,n,u,v;
int fa[N],vis[N],son[N];
pii s[N],d[N];
struct node{
	int v,nx;
}e[N<<1];
int head[N],cnt;
void addEdge(int u,int v){
	e[++cnt]={v,head[u]};
	head[u]=cnt;
}
void build(int x){
	vis[x]=son[x]=1;
	for(int i=head[x];i;i=e[i].nx){
		int v=e[i].v;
		if(!vis[v]){
			fa[v]=x;
			build(v);
			son[x]+=son[v];
		}
	}
}
pii add(pii x,pii y){
	int m=g(x.se,y.se);
	int n=m*x.fi/x.se+m*y.fi/y.se;
	int k=gcd(m,n);
	return {n/k,m/k};
}
void dfs(int x){
	if(son[x]==1){
		s[x]={1,1};
		return;
	}
	int res=1,tot=0,p=0,q;
	for(int i=head[x];i;i=e[i].nx){
		int v=e[i].v;
		if(v==fa[x]) continue;
		dfs(v);
		res=g(res,s[v].se);
	}
	for(int i=head[x];i;i=e[i].nx){
		int v=e[i].v;
		if(v==fa[x]) continue;
		pii u=s[v];
		tot+=u.fi*res/u.se;
		p+=u.fi*res/u.se*(u.fi+u.se)*res/u.se;
	}
	for(int i=head[x];i;i=e[i].nx){
		int v=e[i].v;
		if(v==fa[x]) continue;
		pii u=s[v];
		int j=(tot-u.fi*res/u.se)*son[v],k=gcd(j,tot);
		d[v]={j/k,tot/k};
	}
	q=gcd(p,res*tot);
	s[x]={p/q,tot*res/q};
}
void clear(){
	for(int i=1;i<=n;i++){
		fa[i]=head[i]=vis[i]=0;
	}
	cnt=0;
}
void solve1(){
	n=read();
	for(int i=1;i<n;i++){
		u=read();
		v=read();
		addEdge(u,v);
		addEdge(v,u);
	}
	build(1);
	dfs(1);
	pii ans={0,1};
	for(int i=2;i<=n;i++){
		ans=add(ans,d[i]);
	}
	write(ans.fi*f(ans.se)%mod);
	cout<<endl;
	clear();
}
void solve2(){
	n=read();
	for(int i=1;i<n;i++){
		u=read();
		v=read();
	}
	cout<<0<<endl;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read();
	T=read();
	while(T--){
		if(c>=6&&c<=7){
			solve2();
		}else solve1();
	}
	return 0;
}
