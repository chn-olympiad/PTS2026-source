#include<bits\stdc++.h>
using namespace std;
template<typename T> void read(T &x){
	x=0;
	T w=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') w=-1;
		c=getchar();
	}
	while(isdigit(c)) x=(x<<1)+(x<<3)+(c^48),c=getchar();
	x*=w;
}
template<typename T> void write(T x){
	if(x<0) putchar('-'),x=(~x)+1;
	if(x>9) write(x/10);
	putchar(x%10^48);
}
const int N=1e5+10;
int n;
vector<int>v[N];
int m;
int x[N],y[N];
struct que{
	int s,t,ox,oy,r;
}d[N];
int dep[N],fa[N][22];
void dfs(int u,int ff){
	dep[u]=dep[ff]+1;
	fa[u][0]=ff;
	for(int i=1;i<=20;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int p : v[u]){
		if(p==ff) continue;
		dfs(p,u);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=20;i>=0;i--) if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
	if(x==y) return x;
	for(int i=20;i>=0;i--) if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
int dis(int x,int y){
	return dep[x]+dep[y]-(dep[lca(x,y)]<<1);
}
int vis[N];
map<pair<int,int>,bool>mp;
void solve1(){
	for(int i=1;i<n;i++) vis[x[i]]++,vis[y[i]]++;
	int rt=0;
	for(int i=1;i<=n;i++){
		if(vis[i]==n-1){
			rt=i;
			break;
		}
	}
	for(int i=1;i<=m;i++){
		if(d[i].s==d[i].t) write((int)(d[i].r>=1));
		else if(d[i].s==rt){
			int ans=0;
			if(d[i].ox&&!d[i].oy) ans+=(d[i].r>=2)+(d[i].r>=1);
			else if(!d[i].ox&&d[i].oy) ans+=(d[i].r>=1)+(d[i].r>=2);
			else if(!d[i].ox&&!d[i].oy) ans+=(d[i].r>=2);
			else ans+=(d[i].r>=1)*2+(d[i].r>=2)*2;
			write(ans);
		}
		else if(d[i].t==rt){
			int ans=0;
			if(d[i].ox&&!d[i].oy) ans+=(d[i].r>=2)+(d[i].r>=1);
			else if(!d[i].ox&&d[i].oy) ans+=(d[i].r>=1)+(d[i].r>=2);
			else if(!d[i].ox&&!d[i].oy) ans+=(d[i].r>=2);
			else ans+=(d[i].r>=1)*2+(d[i].r>=2)*2;
			write(ans);
		}
		else{
			int ans=0;
			if((d[i].ox&&!d[i].oy)||(!d[i].ox&&d[i].oy)) ans+=(d[i].r>=3)+(d[i].r>=2)+(d[i].r>=1);
			else if(!d[i].ox&&!d[i].oy) ans+=(d[i].r>=3);
			else ans+=(d[i].r>=1)*3+(d[i].r>=2)*4+(d[i].r>=3)*2;
			write(ans);
		}
		putchar('\n');
	}
}
void solve2(){
	dfs(1,0);
	for(int i=1;i<=m;i++){
		int ans=0;
		if(d[i].ox&&!d[i].oy) ans=1;
		else if(!d[i].ox&&d[i].oy) ans=1;
		else if(!d[i].ox&&!d[i].oy) ans=(d[i].s==d[i].t);
		else ans=dis(d[i].s,d[i].t)+1;
		write(ans);
		putchar('\n');
	}
}
struct p{
	vector<int>nxt;
	bool lf;
	int id;
}g[N];
int cmp(p a,p b){
	if(a.lf&&b.lf) return 0;
	int len=min(a.nxt.size(),b.nxt.size());
	for(int i=0;i<len;i++){
		if(a.nxt[i]==b.nxt[i]) continue;
		if(cmp(g[a.nxt[i]],g[b.nxt[i]])==1) return 1;
		if(cmp(g[a.nxt[i]],g[b.nxt[i]])==2) return 2;
	}
	if(a.nxt.size()>b.nxt.size()) return 1;
	else if(a.nxt.size()<b.nxt.size()) return 2;
	else return 0;
}
bool cmp1(p a,p b){
	return cmp(a,b)<=1;
}
void dfs2(int u,int ff,int rt){
	for(int p : v[u]){
		if(p==ff) continue;
		dfs2(p,u,rt);
	}
	if(u!=rt) g[rt].nxt.emplace_back(u);
}
void dfs1(int u,int ff,int rt){
	bool fl=1;
	for(int p : v[u]){
		if(p==ff) continue;
		fl=0;
		dfs1(p,u,u);
		dfs2(p,u,u);
	}
	if(fl) g[u].nxt.emplace_back(u),g[u].lf=1;
}
int f[55][55];
void solve4(){
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) g[j].id=i;
		dfs1(i,0,i);
		for(int j=1;j<=n;j++){
			int rk=1;
			for(int k=1;k<=j;k++){
				if(cmp(g[j],g[k])==2) rk++;
			}
			f[i][j]=rk;
		}
	}
	for(int i=1;i<=m;i++){
		if(f[d[i].s][d[i].t]<=d[i].r) puts("1");
		else puts("0");
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	read(c);
	read(n);
	for(int i=1;i<n;i++) read(x[i]),read(y[i]),v[x[i]].emplace_back(y[i]),v[y[i]].emplace_back(x[i]);
	read(m);
	for(int i=1;i<=m;i++){
		read(d[i].s),read(d[i].t),read(d[i].ox),read(d[i].oy),read(d[i].r);
	} 
	if(c==1) solve1();
	else if(c==2) solve2();
	else if(5<=c&&c<=6) solve4();
	return 0;
}

