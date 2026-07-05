#include<bits/stdc++.h>
#define MAXN 100005
#define mod
#define look_time cerr<<(clock()-Time)*1.0/CLOCKS_PER_SEC<<"\n"
#define look_memory cerr<<abs(&M2-&M1)/1024.0/1024.0<<"\n"
using namespace std;

inline int read(){
	int x=0,f=1;
	char c=getchar();
	while(c<'0' || c>'9'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0' && c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*f;
}

bool M1;
int type,n,m;
vector<int> edge[MAXN];
int du[MAXN];

void solve1(){
	int cn=0;
	for(int i=1;i<=n;i++){
		if(du[i]==n-1){
			cn=i;
			break;
		}
	}
	m=read();
	vector<int> X,Y;
	while(m--){
		int s,t,ox,oy,r;
		s=read();t=read();ox=read();oy=read();r=read();
		X.clear();Y.clear();
		if(!ox || s==t) X.push_back(s);
		else{
			X.push_back(s);
			if(t!=s) X.push_back(t);
			if(s!=cn&&t!=cn) X.push_back(cn);
		}
		if(!oy || s==t) Y.push_back(t);
		else{
			Y.push_back(s);
			Y.push_back(t);
			if(s!=cn&&t!=cn) Y.push_back(cn);
		}
		int ans=0;
		for(auto x:X){
			for(auto y:Y){
				int num=5;
				if(x==cn){
					if(y==cn) num=1;
					else num=2;
				}else{
					if(y==x) num=1;
					else if(y==cn) num=2;
					else num=3;
				}
				ans+=(num<=r);
			}
		}
		printf("%d\n",ans);
	}
}

int dep[MAXN];
int fa[MAXN][25];
void dfs(int x,int ff){
	dep[x]=dep[ff]+1;
	fa[x][0]=ff;
	for(auto y:edge[x]){
		if(y==ff) continue;
		dfs(y,x);
	}
}
void init(){
	for(int j=1;j<=20;j++){
		for(int i=1;i<=n;i++){
			fa[i][j]=fa[fa[i][j-1]][j-1];
		}
	}
}

int LCA(int a,int b){
	if(dep[a]<dep[b]) swap(a,b);
	int step=dep[a]-dep[b];
	for(int i=0;i<=20;i++){
		if(step&(1<<i)) a=fa[a][i];
	}
	if(a==b) return a;
	for(int i=20;i>=0;i--){
		if(fa[a][i]!=fa[b][i]){
			a=fa[a][i];
			b=fa[b][i];
		}
	}
	return fa[a][0];
}

int get_dis(int x,int y){
	int lca=LCA(x,y);
	return dep[x]-dep[lca]+dep[y]-dep[lca]+1;
}

void solve2(){
	dfs(1,0);
	init();
	m=read();
	while(m--){
		int s,t,ox,oy,r;
		s=read();t=read();ox=read();oy=read();r=read();
		if(s==t){
			puts("1");
		}else{
			if(!ox){
				if(!oy) puts("0");
				else puts("1");
			}else{
				if(!oy) puts("1");
				else{
					int ans=get_dis(s,t);
					printf("%d\n",ans);
				}
			}
		}
	}
}

bool M2;

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int Time=clock();
	type=read();
	n=read();
	for(int i=1;i<n;i++){
		int u,v;
		u=read();v=read();
		edge[u].push_back(v);
		edge[v].push_back(u);
		du[u]++;du[v]++;
	}
	if(type==1){
		solve1();
	}else if(type==2){
		solve2();
	}
	look_time;
	look_memory;
	return 0;
}
