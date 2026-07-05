#include<bits/stdc++.h>
using namespace std;
const int N=100005;
int c,n,head[N],to[N<<1],nex[N<<1],cnt,deg[N],m,fa[17][N],dep[N],maxd[N],q[N],id[N],f[2001][2001],a[N],b[N],g[N],h[N],RT[N],lbf,ID[N];
inline void add(int x,int y){
	to[++cnt]=y,nex[cnt]=head[x],head[x]=cnt;
}
inline void dfs0(int x){
	dep[x]=dep[fa[0][x]]+1;
	for(int i=head[x];i;i=nex[i]){
		int y=to[i];
		if(y==fa[0][x])continue;
		fa[0][y]=x;
		dfs0(y);
	}
}
inline int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=16;i>=0;--i)if(dep[fa[i][x]]>=dep[y])x=fa[i][x];
	if(x==y)return x;
	for(int i=16;i>=0;--i)if(fa[i][x]!=fa[i][y])x=fa[i][x],y=fa[i][y];
	return fa[0][x];
}
vector<int>son[N];
inline void dfs(int x){
	maxd[x]=1;
	for(int i=head[x];i;i=nex[i]){
		int y=to[i];
		if(y==fa[0][x])continue;
		fa[0][y]=x;
		dfs(y);
		son[x].push_back(y);
		maxd[x]=max(maxd[x],maxd[y]+1);
	}
}
inline bool cmp(int x,int y){
	return maxd[x]<maxd[y];
}
inline bool cmp1(int x,int y){
	return id[x]>id[y];
}
inline bool cmp2(int x,int y){
	int siz=min(son[x].size(),son[y].size());
	for(int i=0;i<siz;++i){
		if(id[son[x][i]]<id[son[y][i]])return 1;
		if(id[son[x][i]]>id[son[y][i]])return 0;
	}
	if(son[x].size()<son[y].size())return 1;
	if(son[x].size()>son[y].size())return 0;
	return x<y;
}
inline void dp(int x){
	int MAX=g[x];
	for(int i=0;i<son[x].size();++i){
		int y=son[x][i];
		g[y]=MAX+1;
		MAX=max(MAX,maxd[y]+1);
	}
	MAX=0;
	int siz=son[x].size();
	for(int i=siz-1;i>=0;--i){
		int y=son[x][i];
		g[y]=max(g[y],MAX+1);
		MAX=max(MAX,maxd[y]+1);
	}
	for(int i=0;i<son[x].size();++i)dp(son[x][i]);
}
bitset<N>bs[101];
bool lcq[N];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	int x,y;
	for(int i=1;i<n;++i){
		scanf("%d%d",&x,&y);
		add(x,y),add(y,x);
		++deg[x],++deg[y];
	}
	scanf("%d",&m);
	if(c==1){
		int rt=1;
		while(deg[rt]!=n-1)++rt;
		int s,t,o,p,r,A,B;
		while(m--){
			A=B=0;
			scanf("%d%d%d%d%d",&s,&t,&o,&p,&r);
			if(o){
				a[++A]=s;
				if(s!=t){
					a[++A]=t;
					if(s!=rt&&t!=rt)a[++A]=rt;
				}
			}
			else a[++A]=s;
			if(p){
				b[++B]=s;
				if(s!=t){
					b[++B]=t;
					if(s!=rt&&t!=rt)b[++B]=rt;
				}
			}
			else b[++B]=t;
			int ans=0;
			for(int i=1;i<=A;++i){
				int x=a[i];
				for(int j=1;j<=B;++j){
					int y=b[j];
					if(x==rt){
						if(y==rt)++ans;
						else if(r>=2)++ans;
					}
					else{
						if(y==x)++ans;
						else if(y==rt){
							if(r>=2)++ans;
						}
						else{
							if(r>=3)++ans;
						}
					}
				}
			}
			printf("%d\n",ans);
		}
		return 0;
	}
	if(c==2){
		dfs0(1);
		for(int i=1;i<17;++i)for(int j=1;j<=n;++j)fa[i][j]=fa[i-1][fa[i-1][j]];
		int s,t,o,p,r;
		while(m--){
			scanf("%d%d%d%d%d",&s,&t,&o,&p,&r);
			if(s==t){
				puts("1");
				continue;
			}
			int x=lca(s,t);
			if(o&&p){
				printf("%d\n",dep[s]-dep[x]+1+dep[t]-dep[x]);
			}
			else if(o||p)puts("1");
			else puts("0");
		}
		return 0;
	}
	if(c>=5&&c<=8){
		for(int rt=1;rt<=n;++rt){
			fa[0][rt]=0;
			for(int i=1;i<=n;++i)son[i].clear();
			dfs(rt);
			for(int i=1;i<=n;++i)q[i]=i;
			stable_sort(q+1,q+n+1,cmp);
			int tot=0;
			for(int l=1;l<=n;){
				int r=l;
				while(r<n&&maxd[q[r+1]]==maxd[q[l]])++r;
				for(int i=l;i<=r;++i)sort(son[q[i]].begin(),son[q[i]].end(),cmp1);
				sort(q+l,q+r+1,cmp2);
				id[q[l]]=++tot;
				for(int i=l+1;i<=r;++i){
					bool cm=1;
					if(son[q[i-1]].size()!=son[q[i]].size())cm=0;
					else{
						for(int j=0;j<son[q[i]].size();++j)if(id[son[q[i-1]][j]]!=id[son[q[i]][j]]){
							cm=0;
							break;
						}
					}
					if(!cm)++tot;
					id[q[i]]=tot;
				}
				l=r+1;
			}
			f[rt][q[n]]=1;
			for(int i=n-1;i;--i){
				if(id[q[i]]==id[q[i+1]])f[rt][q[i]]=f[rt][q[i+1]];
				else f[rt][q[i]]=n-i+1;
			}
		}
		int s,t,o,p,r;
		while(m--){
			scanf("%d%d%d%d%d",&s,&t,&o,&p,&r);
			if(f[s][t]<=r)puts("1");
			else puts("0");
		}
		return 0;
	}
	dfs(1);
	g[1]=1;
	dp(1);
	for(int x=1;x<=n;++x){
		int MAX=g[x],num=1;
		h[x]=fa[0][x];
		for(int i=0;i<son[x].size();++i){
			int y=son[x][i];
			if(MAX<maxd[y]+1)MAX=maxd[y]+1,num=1,h[x]=y;
			else if(MAX==maxd[y]+1)++num,h[x]=0;
		}
		if(num!=1){
			RT[++lbf]=x;
			ID[x]=lbf;
		}
	}
	int s,t,o,p,r;
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&o,&p,&r);
		if(s==t){
			puts("1");
			continue;
		}
		if(h[s]){
			if(h[s]==t)puts("1");
			else puts("0");
			continue;
		}
		if(!lcq[s]){
			lcq[s]=1;
			int rt=s;
			fa[0][rt]=0;
			for(int i=1;i<=n;++i)son[i].clear();
			dfs(rt);
			for(int i=1;i<=n;++i)q[i]=i;
			stable_sort(q+1,q+n+1,cmp);
			int tot=0;
			for(int l=1;l<=n;){
				int r=l;
				while(r<n&&maxd[q[r+1]]==maxd[q[l]])++r;
				for(int i=l;i<=r;++i)sort(son[q[i]].begin(),son[q[i]].end(),cmp1);
				sort(q+l,q+r+1,cmp2);
				id[q[l]]=++tot;
				for(int i=l+1;i<=r;++i){
					bool cm=1;
					if(son[q[i-1]].size()!=son[q[i]].size())cm=0;
					else{
						for(int j=0;j<son[q[i]].size();++j)if(id[son[q[i-1]][j]]!=id[son[q[i]][j]]){
							cm=0;
							break;
						}
					}
					if(!cm)++tot;
					id[q[i]]=tot;
				}
				l=r+1;
			}
			g[q[n]]=1;
			for(int i=n-1;i;--i){
				if(id[q[i]]==id[q[i+1]])g[q[i]]=g[q[i+1]];
				else g[q[i]]=n-i+1;
				if(g[q[i]]>2)break;
				bs[ID[rt]][q[i]]=1;
			}
		}
		if(bs[ID[s]][t])puts("1");
		else puts("0");
	}
}
