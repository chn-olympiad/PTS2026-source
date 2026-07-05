//industry 19 4 1024
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N=1e6+5;
const int M=2e3+5; 

int sid,n,x,y,q,s,t,ox,oy,r,mx;
int tot,head[N],nex[N],to[N],in[N];
int f[M][M],g[M][M],a[M][M],h[N];
int dep[N],fa[N][22];
vector<int> son[N];

inline void add(int x,int y){
	tot++;
	nex[tot]=head[x];
	head[x]=tot;
	to[tot]=y;
}

inline bool cmp(int x,int y){
	if(a[x][y]!=-1) return a[x][y];
	int Mn=min(son[x].size(),son[y].size());
	for(int i=0;i<Mn;++i){
		if(h[son[x][i]]==h[son[y][i]]) continue;
		a[x][y]=cmp(son[x][i],son[y][i]);
		return a[x][y];
	}
	a[x][y]=(son[x].size()>son[y].size());
	return a[x][y];
}

inline int get(int x){
	x^=(x<<51);
	x^=(x>>3);
	x^=(x<<17);
	x^=(x>>23);
	x^=(x<<31);
	return x;
}

inline void dfs0(int x,int ft){
	fa[x][0]=ft;
	dep[x]=dep[ft]+1;
	for(int i=1;i<=20;++i) fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=head[x];i;i=nex[i]){
		int y=to[i];
		if(y==ft) continue;
		dfs0(y,x);
	}
}

inline void dfs1(int x,int ft){
	h[x]=114514;
	son[x].clear();
	for(int i=head[x];i;i=nex[i]){
		int y=to[i];
		if(y==ft) continue;
		dfs1(y,x);
		h[x]+=get(h[y]);
		son[x].push_back(y);
	}
}

inline void dfs2(int x){
	for(int i=0;i<son[x].size();++i){
		int y=son[x][i];
		dfs2(y);
	}
	sort(son[x].begin(),son[x].end(),cmp);
}

inline void dfs3(int x,int fa){
	dfs1(x,0);dfs2(x);
	for(int j=1;j<=n;++j) f[x][j]=j;
	sort(f[x]+1,f[x]+n+1,cmp);
	for(int j=1;j<=n;++j){
		if(h[f[x][j]]==h[f[x][j-1]]) g[x][f[x][j]]=g[x][f[x][j-1]];
		else g[x][f[x][j]]=j;
	}
	for(int i=head[x];i;i=nex[i]){
		int y=to[i];
		if(y==fa) continue;
		for(int j=1;j<=n;++j) a[j][x]=a[x][j]=a[j][y]=a[y][j]=-1;
		dfs3(y,x);
		for(int j=1;j<=n;++j) a[j][x]=a[x][j]=a[j][y]=a[y][j]=-1;
	}
}

inline int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=20;i>=0;--i){
		if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
	}
	if(x==y) return x;
	for(int i=20;i>=0;--i){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}

inline int dis(int x,int y){
	return dep[x]+dep[y]-dep[lca(x,y)]*2;
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>sid>>n;
	for(int i=1;i<n;++i){
		cin>>x>>y;
		add(x,y),add(y,x);
		in[x]++,in[y]++;
	}
	for(int i=1;i<=n;++i){
		if(in[i]>in[mx]) mx=i;
	}
	dfs0(1,0);
	if(n<=2000){
		for(int i=1;i<=n;++i){
			for(int j=1;j<=n;++j){
				a[i][j]=-1;
			}
		}
		dfs3(1,0);
	}else{
		;
	}
	cin>>q;
	while(q--){
		cin>>s>>t>>ox>>oy>>r;
		if(r==1){
			if(ox&&oy) cout<<dis(s,t)+1<<"\n";
			else if(!ox&&!oy) cout<<(s==t)<<"\n";
			else cout<<"1\n"; 
		}else if(n<=2000){
			cout<<(g[s][t]<=r)<<"\n";
		}else{
			int ans=0;
			if(ox&&oy) ans+=dis(s,t)+1;
			else if(!ox&&!oy) ans+=(s==t);
			else ans++;
			if(s!=t){
				if(s==mx||t==mx){
					ans+=(r>=2); 
					if(ox&&oy) ans+=(r>=2);
				}else{
					ans+=(r>=3);
					if(ox&&oy){
						ans+=(r>=2);	
						ans+=(r>=2);
						ans+=(r>=2);
						ans+=(r>=2);
						ans+=(r>=3);
					}else if(ox){
						ans+=(r>=2);
					}else if(oy){
						ans+=(r>=2);
					}
				}
			}
			cout<<ans<<"\n";
		}
	}
	return 0;
}
