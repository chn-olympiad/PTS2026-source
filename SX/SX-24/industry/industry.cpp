#include<bits/stdc++.h>
using namespace std;
#define N 100010
typedef long long ll;
int D,n,m,p,fa[N][18],dep[N];
vector<int> e[N];
void dfs1(int u,int f){
	dep[u]=dep[f]+1;
	fa[u][0]=f;
	for(int i=1;i<18;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
	for(int v:e[u])if(v!=f){
		dfs1(v,u);
	}
}
int LCA(int x,int y){
	if(x==y)return x;
	if(dep[x]<dep[y])swap(x,y);
	for(int i=17;i>=0;i--)if(dep[x]-(1<<i)>=dep[y])x=fa[x][i];
	if(x==y)return x;
	for(int i=17;i>=0;i--)if(fa[x][i]!=fa[y][i])
		x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
inline int query1(int x,int y){
	if(x==y)return 1;
	if(x==p||y==p)return 2;
	return 3;
}
void solve1(){
	for(int i=1;i<=n;i++)if(e[i].size()>1){p=i;break;}
	scanf("%d",&m);
	for(int i=1,s,t,ox,oy,r;i<=m;i++){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		int ans=0;
		vector<int> ch;ch.push_back(s);
		if(s!=p&&t!=p&&s!=t)ch.push_back(p);
		if(s!=t)ch.push_back(t);
		for(int a:ch)for(int b:ch){
			if((ox||a==s)&&(oy||b==t))ans+=query1(a,b)<=r;
		}
		printf("%d\n",ans);
	}
}
void solve2(){
	dfs1(1,0);
	scanf("%d",&m);
	for(int i=1,s,t,ox,oy,r;i<=m;i++){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		int d=LCA(s,t),len=dep[s]+dep[t]-dep[d]*2+1;
		if(!ox&&!oy)printf("%d\n",s==t);
		else if(ox^oy)printf("%d\n",1);
		else printf("%d\n",len);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&D,&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(D==1)solve1();
	else solve2();
}