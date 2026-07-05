#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+5;
int c,n,m,juhuageng,dep[maxn],fa[maxn][20],siz[maxn];
vector<int>e[maxn];
void dfs(int x,int ff){
	siz[x]=1;
	for(int i=1;i<=log2(dep[x]-dep[1]);i++)
		fa[x][i]=fa[fa[x][i-1]][i-1];
	for(auto to:e[x]){
		if(to==ff)continue;
		fa[to][0]=x;
		dep[to]=dep[x]+1;
		dfs(to,x);
		siz[x]+=siz[to];
	}
}int lca(int a,int b){
	if(dep[a]>dep[b])swap(a,b);
	for(int i=log2(dep[b]-dep[1]);i;i--){
		if(dep[fa[b][i]]>=dep[a])b=fa[b][i];
	}if(a==b)return a;
	for(int i=log2(dep[b]-dep[1]);i;i--){
		if(fa[b][i]!=fa[a][i])a=fa[a][i],b=fa[b][i];
	}return fa[a][0];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	int forjuhualst1=0,forjuhualst2=0;
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
		if(u==forjuhualst1||u==forjuhualst2)juhuageng=u;
		if(v==forjuhualst1||v==forjuhualst2)juhuageng=v;
		forjuhualst1=u,forjuhualst2=v;
	}scanf("%d",&m);
	dfs(1,0);
	while(m--){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(c==1){
			int cntone=0,cnttwo=0,cntthr=0;
			if(s!=juhuageng&&ox==1){
				if(t!=juhuageng&&oy==1)cntthr+=2,cnttwo+=4,cntone+=3;
				if(t!=juhuageng&&oy==0)cntthr++,cnttwo++,cntone++;
				if(t==juhuageng&&oy==1)cntone+=2,cnttwo+=2;
				if(t==juhuageng&&oy==0)cntone++,cnttwo++;
			}if(s==juhuageng&&ox==1){
				if(t!=juhuageng&&oy==1)cntone+=2,cnttwo+=2;
				if(t!=juhuageng&&oy==0)cntone++,cnttwo++;
				if(t==juhuageng&&oy==1)cntone++;
				if(t==juhuageng&&oy==0)cntone++;
			}if(s!=juhuageng&&ox==0){
				if(t!=juhuageng&&oy==1)cntthr++,cnttwo++,cntone++;
				if(t!=juhuageng&&oy==0)cntthr++;
				if(t==juhuageng&&oy==1)cntone++,cnttwo++;
				if(t==juhuageng&&oy==0)cnttwo++;
			}if(s==juhuageng&&ox==0){
				if(t!=juhuageng&&oy==1)cntone++,cnttwo++;
				if(t!=juhuageng&&oy==0)cnttwo++;
				if(t==juhuageng&&oy==1)cntone++;
				if(t==juhuageng&&oy==0)cntone++;
			}if(r==1)printf("%d\n",cntone);
			if(r==2)printf("%d\n",cntone+cnttwo);
			if(r>=3)printf("%d\n",cntone+cnttwo+cntthr);
		}if(c==2){
			if(ox==0&&oy==0)printf("0\n");
			else if((ox==0&&oy==1)||(ox==1&&oy==0))printf("1\n");
			else{
				int dist=dep[s]+dep[t]-2*dep[lca(s,t)];
				printf("%d\n",dist+1);
			}
		}if(c==3||c==4){
			dfs(s,0);
			int max1=0;
			for(auto to:e[s]){
				max1=max(max1,siz[to]);
			}if(max1==siz[t])printf("1\n");
			else printf("0\n");
		}
	}
	return 0;
}
