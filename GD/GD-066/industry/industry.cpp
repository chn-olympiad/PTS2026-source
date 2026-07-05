#include<bits/stdc++.h>
#define ll long long
#define eb push_back
#define ull unsigned ll
#define pii pair<int,int>
#define fi first
#define se second
#define mems(arr,x) memset(arr,x,sizeof(arr))
#define memc(arr1,arr2) memcpy(arr1,arr2,sizeof(arr2))
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;
bool mem1;
namespace OIMATT{
	const int maxn=1e5+10;
	vector<int> son[maxn],G[maxn];
	int n,q;
	int fa[20][maxn],dep[maxn];
	ull H1[maxn],H2[maxn];
	void dfs1(int u,int ft){dep[u]=dep[fa[0][u]=ft]+1;for(int t:G[u])if(t^ft)dfs1(t,u);}
	inline int LCA(int x,int y){
		if(dep[x]<dep[y])	swap(x,y);
		for(int i=19;~i;i--)if(dep[fa[i][x]]>=dep[y])x=fa[i][x];
		if(x==y)	return x;
		for(int i=19;~i;i--)if(fa[i][x]^fa[i][y])x=fa[i][x],y=fa[i][y];
		return fa[0][x];
	}
	bool cmp(int u,int v){
		if(H1[u]==H1[v]&&H2[u]==H2[v])	return false;
		if(!son[u].size())	return false;
		if(!son[v].size())	return true;
		for(int i=0;i<min(son[u].size(),son[v].size());i++){
			int x=son[u][i],y=son[v][i];
			if(H1[x]==H1[y]&&H2[x]==H2[y])	continue;
			if(cmp(x,y))	return true;
			return false;
		}
		return son[u].size()>son[v].size();
	}
	void dfs2(int u,int ft){
		H1[u]=0;
		for(int t:son[u])if(t^ft)dfs2(t,u),H1[u]+=H1[t],H2[u]+=H2[t];
		H1[u]=(H1[u]<<3)^(202603081242ull);
		H2[u]=(H2[u]<<40)^(203180306202ull);
	}
	void dfs(int u){
		for(int t:son[u])dfs(t);
		sort(son[u].begin(),son[u].end(),cmp);
	}
	void bld(int u,int ft){son[u].clear();for(int t:G[u])if(t^ft)son[u].eb(t),bld(t,u);}
	void matt(){
		scanf("%d",&n);
		for(int i=1;i<n;i++){int u,v;scanf("%d%d",&u,&v);G[u].eb(v);G[v].eb(u);}
		dfs1(1,0);for(int i=1;i<20;i++)for(int u=1;u<=n;u++)fa[i][u]=fa[i-1][fa[i-1][u]];
		scanf("%d",&q);
		for(int _=1;_<=q;_++){
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(r==1){
				if(!ox&&!oy)	printf("%d\n",s==t);
				else if(ox+oy==1)	puts("1");
				else printf("%d\n",dep[s]+dep[t]-(dep[LCA(s,t)]<<1)+1);
			}
			else{
				bld(s,0);dfs2(s,0);dfs(s);
				int rk=1;
				for(int i=1;i<=n;i++)if(i^t){rk+=cmp(i,t);if(rk>r)break;}
				printf("%d\n",rk<=r);
			}
		}
	}
}
bool mem2;
int main(){
	freopen("industry.in","r",stdin);freopen("industry.out","w",stdout);
	debug("%.2fMB\n",abs(&mem1-&mem2)/1024./1024);
	double sta=clock();
	int T=1;scanf("%*d");while(T--)OIMATT::matt();
	debug("%.0fms\n",(clock()-sta)/CLOCKS_PER_SEC*1000);
}