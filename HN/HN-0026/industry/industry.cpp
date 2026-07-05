#include<bits/stdc++.h>
//#define int long long
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-f;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
int buf[1<<10];
inline void print(int x,char ch=' '){
	if(x<0) putchar('-'),x=-x;
	int tot=0;
	do{
		buf[++tot]=x%10;
		x/=10;
	}while(x);
	for(int i=tot;i;i--)
		putchar(buf[i]+'0');
	putchar(ch);
}
const int MAXN=1e5+5;
bool Mbe;
int cid;
int n,m;
vector<int> e[MAXN];

struct node{
	int dad,dep,son,siz;
	int top,dfn;
}a[MAXN];
int tot;
void dfs1(int x,int dad,int dep){
	a[x].dad=dad;
	a[x].dep=dep;
	a[x].siz=1;
	for(int to:e[x]){
		if(to==dad) continue;
		dfs1(to,x,dep+1);
		a[x].siz+=a[to].siz;
		if(a[to].siz>=a[a[x].son].siz)
			a[x].son=to;
	}
}
void dfs2(int x,int top){
	a[x].dfn=++tot;
	a[x].top=top;
	if(!a[x].son) return ;
	dfs2(a[x].son,top);
	for(int to:e[x]){
		if(to==a[x].dad||to==a[x].son) continue;
		dfs2(to,to);
	}
}
int lca(int u,int v){
	while(a[u].top!=a[v].top){
		if(a[a[u].top].dep<a[a[v].top].dep) swap(u,v);
		u=a[a[u].top].dad;
	}
	return a[u].dep<a[v].dep?u:v;
}

const int N=2e3+5;
int f[N],g[N][N];
bool cmp(int x,int y){
	return f[x]<f[y];
}
vector<int> son[N];
bool flag[N];
int op[N];
int check(int x,int y){
	for(int i=0;i<min(son[x].size(),son[y].size());i++){
		if(f[son[x][i]]<f[son[y][i]]) return 1;
		if(f[son[x][i]]>f[son[y][i]]) return 0;
	}
	if(son[x].size()>son[y].size()) return 1;
	if(son[x].size()<son[y].size()) return 0;
	return 2;
}
void dfs3(int x,int dad){
	for(int to:e[x]){
		if(to==dad) continue;
		dfs3(to,x);
		son[x].push_back(to);
	}
	sort(son[x].begin(),son[x].end(),cmp);
	for(int i=1;i<=n;i++)
		if(flag[i]) op[i]=check(x,i);
	f[x]=1;
	for(int i=1;i<=n;i++){
		if(flag[i]){
			if(op[i]==0) f[x]++;
			else if(op[i]==1) f[i]++;
		}
	}
	flag[x]=1;
}

void insert(int x){
	for(int i=1;i<=n;i++)
		if(flag[i]) op[i]=check(x,i);
	f[x]=1;
	for(int i=1;i<=n;i++){
		if(flag[i]){
			if(op[i]==0) f[x]++;
			else if(op[i]==1) f[i]++;
		}
	}
	flag[x]=1;
}
void erase(int x){
	for(int i=1;i<=n;i++)
		if(flag[i]) op[i]=check(x,i);
	for(int i=1;i<=n;i++)
		if(flag[i]&&op[i]==1) f[i]--;
	f[x]=flag[x]=0;
}
void dfs4(int x,int dad){
	for(int i=1;i<=n;i++) g[x][i]=f[i];

	vector<int> cpy1=son[x];
	for(int to:e[x]){
		if(to==dad) continue;
		vector<int> cpy2=son[to];

		erase(x);
		erase(to);

		son[x].clear();
		son[to].clear();
		for(int y:e[x])
			if(y!=to) son[x].push_back(y);
		sort(son[x].begin(),son[x].end(),cmp);
		insert(x);

		for(int y:e[to])
			son[to].push_back(y);
		sort(son[to].begin(),son[to].end(),cmp);
		insert(to);

		dfs4(to,x);

		erase(to);
		erase(x);

		son[x]=cpy1;
		son[to]=cpy2;

		insert(to);
		insert(x);
	}
}

int dis[MAXN],mx[MAXN];
void dfs5(int x,int dad){
	for(int to:e[x]){
		if(to==dad) continue;
		dfs5(to,x);
		dis[x]=max(dis[x],dis[to]+1);
	}
}
void dfs6(int x,int dad){
	int mx1=-1,mx2=-1;
	for(int to:e[x]){
		if(!mx[x]) mx[x]=to;
		else if(dis[to]>dis[mx[x]]) mx[x]=to;

		if(dis[to]>mx1){
			mx2=mx1;
			mx1=dis[to];
		}
		else if(dis[to]>mx2)
			mx2=dis[to];
	}
	dis[x]=mx1+1;
	for(int to:e[x]){
		if(to==dad) continue;
		int p1=dis[x],p2=dis[to];
		dis[x]=mx2+1;
		dfs6(to,x);
		dis[x]=p1;
		dis[to]=p2;
	}
}
bool Med;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cid=read();
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}

	dfs1(1,1,1);
	dfs2(1,1);
	if(cid==1){
		int rot;
		for(int i=1;i<=n;i++)
			if(e[i].size()==n-1) rot=i;
		m=read();
		for(int i=1;i<=m;i++){
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			vector<int> x,y;
			if(ox==0) x.push_back(s);
			else{
				int u=s,v=t;
				while(u!=v){
					if(a[u].dep<a[v].dep) swap(u,v);
					x.push_back(u);
					u=a[u].dad;
				}
				x.push_back(u);
			}
			if(oy==0) y.push_back(t);
			else{
				int u=s,v=t;
				while(u!=v){
					if(a[u].dep<a[v].dep) swap(u,v);
					y.push_back(u);
					u=a[u].dad;
				}
				y.push_back(u);
			}

			int ans=0;
			for(auto p:x){
				for(auto q:y){
					int rk;
					if(p==rot){
						if(q==rot) rk=1;
						else rk=2;
					}
					else{
						if(q==p) rk=1;
						else if(q==rot) rk=2;
						else rk=3;
					}
					ans+=(rk<=r);
				}
			}
			print(ans,'\n');
		}
	}
	else if(cid==2){
		m=read();
		while(m--){
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			
			int ans;
			if(ox==0){
				if(oy==0){
					if(s==t) ans=1;
					else ans=0;
				}
				else ans=1;
			}
			else{
				if(oy==0) ans=1;
				else ans=a[s].dep+a[t].dep-a[lca(s,t)].dep*2+1;
			}
			print(ans,'\n');
		}
	}
	else if(cid==3||cid==4){
		dfs5(1,0);
		dfs6(1,0);
		m=read();
		while(m--){
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			if(t==mx[s]) print(1,'\n');
			else print(0,'\n');
		}
	}
	else{
		dfs3(1,0);
		dfs4(1,0);

		m=read();
		while(m--){
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			if(g[s][t]<=r) print(1,'\n');
			else print(0,'\n');
		}
	}
	return 0;
}