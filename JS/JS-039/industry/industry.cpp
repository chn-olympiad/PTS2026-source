#include<stdio.h>
#include<vector>
#include<queue>
#include<algorithm>

using namespace std;

const int N=100005;

int c,n,m,fa[N],dep[N],sz[N],sn[N],tp[N];
vector<int> e[N];

void dfs1(int x){
	dep[x]=dep[fa[x]]+1;
	sz[x]=1;

	for(int v:e[x])
		if(v!=fa[x]){
			fa[v]=x;
			dfs1(v);
			sz[x]+=sz[v];

			if(sz[v]>sz[sn[x]]) sn[x]=v;
		}
}

void dfs2(int x,int t){
	tp[x]=t;

	if(sn[x]) dfs2(sn[x],t);

	for(int v:e[x])
		if(v!=fa[x]&&v!=sn[x])
			dfs2(v,v);
}

int lca(int x,int y){
	while(tp[x]!=tp[y])
		if(dep[tp[x]]>dep[tp[y]]) x=fa[tp[x]];
		else y=fa[tp[y]];
	
	return dep[x]<dep[y]?x:y;
}

void solve1(){
	int op=0,s,t,ox,oy,r,u,v,i,res;
	vector<int> a,b;

	for(i=1;i<=n;i++)
		if(e[i].size()==n-1){
			op=i;
			break;
		}

	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		u=lca(s,t);
		a.clear();
		b.clear();

		for(v=t;v!=u;v=fa[v]) a.push_back(v);

		reverse(a.begin(),a.end());

		for(v=s;v!=u;v=fa[v]) b.push_back(v);

		b.push_back(u);

		for(int x:a) b.push_back(x);

		if(ox) a=b;
		else{
			a.clear();
			a.push_back(s);
		}

		if(!oy){
			b.clear();
			b.push_back(t);
		}

		res=0;

		for(int x:a)
			for(int y:b){
				if(x==op){
					if(y==x||r>1) res++;
				}else{
					if(y==x||(y==op&&r>1)||r>2) res++;
				}
			}

		printf("%d\n",res);
	}
}

void solve2(){
	int s,t,ox,oy,r;

	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);

		if(!ox&&!oy) printf("%d\n",s==t);
		else if(!ox||!oy) puts("1");
		else printf("%d\n",dep[s]+dep[t]-dep[lca(s,t)]*2+1);
	}
}

void solve3(){
	int s,t,ox,oy,r;

	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		printf("%d\n",s==t||fa[s]==t||fa[t]==s);
	}
}

int rkn,rk[N],a[N],b[N],dg[N];
vector<int> h[N];

inline bool cmp(int x,int y){
	for(int i=0;i<h[x].size()&&i<h[y].size();i++)
		if(h[x][i]<h[y][i]) return true;
		else if(h[x][i]>h[y][i]) return false;

	return h[x].size()==h[y].size()?x<y:h[x].size()<h[y].size();
}

inline bool equ(int x,int y){
	if(h[x].size()!=h[y].size()) return false;

	for(int i=0;i<h[x].size();i++)
		if(h[x][i]!=h[y][i]) return false;

	return true;
}

void dfs(int x){
	for(int v:e[x])
		if(v!=fa[x]){
			fa[v]=x;
			dg[x]++;
			dfs(v);
		}
}

void calc(int x){
	int i,t;

	for(i=0;i<=n;i++) fa[i]=rk[i]=dg[i]=0,h[i].clear();

	dfs(x);
	rkn=0;
	queue<int> q1,q2;

	for(i=1;i<=n;i++)
		if(!dg[i]) q1.push(i);

	while(!q1.empty()){
		t=0;

		while(!q1.empty()){
			a[++t]=q1.front();
			q1.pop();
			q2.push(a[t]);
		}

		for(i=1;i<=t;i++)
			sort(h[a[i]].rbegin(),h[a[i]].rend());

		sort(a+1,a+t+1,cmp);

		for(i=1;i<=t;i++){
			if(i==1||!equ(a[i],a[i-1])) rk[a[i]]=++rkn;
			else rk[a[i]]=rkn;
		}

		while(!q2.empty()){
			x=q2.front();
			q2.pop();

			if(!fa[x]) continue;

			h[fa[x]].push_back(rk[x]);

			if(!--dg[fa[x]]) q1.push(fa[x]);
		}
	}

	// for(i=1;i<=n;i++)
	// 	printf("%d%c",rk[i]," \n"[i==n]);
}

void solve4(){
	int s,t,ox,oy,r,i;

	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		calc(s);

		for(i=1;i<=n;i++)
			r-=(rk[i]>rk[t]);

		printf("%d\n",r>0);
	}
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);

	scanf("%d%d",&c,&n);

	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}

	dfs1(1);
	dfs2(1,1);
	scanf("%d",&m);

	if(c==1) solve1();
	else if(c==2) solve2();
	else solve4();

	return 0;
}