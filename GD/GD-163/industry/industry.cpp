#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+15;

int n,m;
vector<int> G[maxn];
struct query{
	int s,t,ox,oy,r;
}q[maxn];

void input(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i)G[i].clear();
	for(int i=1,u,v;i<n;++i){
		scanf("%d%d",&u,&v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	scanf("%d",&m);
	for(int i=1;i<=m;++i)scanf("%d%d%d%d%d",&q[i].s,&q[i].t,&q[i].ox,&q[i].oy,&q[i].r);
}
namespace N1{
int fa[maxn],dep[maxn],h[maxn];
vector<int> bb;
struct node{
	int val,id;
	bool operator < (const node &b) const{return val>b.val;}
};
priority_queue<node> pq; 
void dfs(int u){
	dep[u]=dep[fa[u]]+1;
	h[u]=1;
	for(int v:G[u]){
		if(v==fa[u])continue;
		bb.push_back(v);
		fa[v]=u;
		dfs(v);
		h[u]=max(h[u],h[v]+1);
	}
	pq.push({h[u],u});
}
int rk[maxn];
bool cmp(const int &x,const int &y){
	return rk[x]>rk[y];
}
int tmp[maxn],t;
void solveA(){
	vector<int> cnt(n+1,0);
	for(int i=1;i<=m;++i)cnt[q[i].s]++,cnt[q[i].t==q[i].s?0:q[i].t]++;
	int x=0;
	for(int i=1;i<=n;++i)if(cnt[i]==n)x=i;
	assert(x);
	dfs(x);
//	int cur=0;
//	for(int i=1;i<=n;++i){
//		t=0;
//		while(!pq.empty()&&pq.top().val==i){
//			tmp[++t]=pq.top().id;
//			pq.pop();
//		}
//		for(int i=1;i<=t;++i)sort(bb[tmp[i]].begin(),bb[tmp[i]].end(),cmp);
//		sort(&tmp[1],&tmp[t+1],cmp2);
//		for(int i=1;i<=t;++i){
//			if(eq(tmp[i-1],tmp[i]))rk[tmp[i]]=cur;
//			else rk[tmp[i]]=++cur;
//		} 
//	}
//	for(int i=1;i<=n;)
}
}using N1::solveA;
namespace N2{
int fa[maxn],top[maxn],dep[maxn],sz[maxn],son[maxn];
void dfs(int u){
	dep[u]=dep[fa[u]]+1;
	sz[u]=1;son[u]=0;
	for(int v:G[u]){
		if(v==fa[u])continue;
		fa[v]=u;
		dfs(v);
		sz[u]+=sz[v];
		if(sz[v]>sz[son[u]])son[u]=v;
	}
}
void dfs(int u,int tp){
	top[u]=tp;
	if(son[u])dfs(son[u],tp);
	for(int v:G[u]){
		if(v==fa[u]||v==son[u])continue;
		dfs(v,v);
	}
}
int lca(int u,int v){
	while(top[u]!=top[v]){
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		u=fa[top[u]];
	}
	return dep[u]>dep[v]?v:u;
}
void solver1(){
	dfs(1);
	dfs(1,1);
	for(int i=1;i<=m;++i){
		if(q[i].ox&&q[i].oy){
			printf("%d\n",dep[q[i].s]+dep[q[i].t]-2*dep[lca(q[i].s,q[i].t)]+1);
		}else if(q[i].ox||q[i].oy)puts("1");
		else printf("%d\n",q[i].s==q[i].t);
//		_sleep(500);
	}
} 
}using N2::solver1;
namespace N3{
int fa[maxn],h[maxn],rk[maxn];
vector<int> b[maxn];
bool cmp(int x,int y){
	return rk[x]>rk[y];
}
bool equal(int x,int y){
	if(b[x].size()!=b[y].size())return 0;
	for(int i=0;i<b[x].size();++i)if(rk[b[x][i]]!=rk[b[y][i]])return 0;
	return 1;
}
bool cmp2(int x,int y){
	for(int i=0;i<min(b[x].size(),b[y].size());++i)if(rk[b[x][i]]!=rk[b[y][i]])return rk[b[x][i]]<rk[b[y][i]];
	return b[x].size()<b[y].size();
}
struct node{
	int val,id;
	bool operator < (const node &b) const{return val>b.val;}
};
priority_queue<node> pq;
void dfs(int u){
	h[u]=1;
	for(int v:G[u]){
		if(v==fa[u])continue;
		fa[v]=u;
		b[u].push_back(v);
		dfs(v);
		h[u]=max(h[u],h[v]+1);
	}
	pq.push({h[u],u});
}
int tmp[maxn],t;
void solveoo00(){
	for(int i=1;i<=m;++i){
		fa[q[i].s]=0;
		dfs(q[i].s);
		for(int i=1;i<=n;++i)rk[i]=0;
		int cur=0;
		for(int i=1;i<=n;++i){
			t=0;while(!pq.empty()&&pq.top().val==i)tmp[++t]=pq.top().id,pq.pop();
			for(int i=1;i<=t;++i)sort(b[tmp[i]].begin(),b[tmp[i]].end(),cmp);
			sort(&tmp[1],&tmp[t+1],cmp2);
			for(int i=1;i<=t;++i){
				if(equal(tmp[i-1],tmp[i]))rk[tmp[i]]=cur;
				else rk[tmp[i]]=++cur;
			}
		}
		for(int i=1;i<=n;++i)rk[i]=n-rk[i]+1;
		vector<int> sum(n+1,0);
		for(int i=1;i<=n;++i)sum[rk[i]]++;
		for(int i=1;i<=n;++i)sum[i]+=sum[i-1];
		printf("%d\n",sum[rk[q[i].t]-1]+1<=q[i].r);
	}
}
}using N3::solveoo00;

int C,T;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
//	freopen("D:\\day2\\industry\\industry9.in","r",stdin);
//	freopen("D:\\day2\\industry\\industry.out","w",stdout);
	scanf("%d",&C);T=1;
	while(T--){
		input();
		if(C==1)solveA();
		else if(C==2)solver1();
		else if(C>=3&&C<=11)solveoo00();
	}
}

