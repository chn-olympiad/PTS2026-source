#include<bits/stdc++.h>
#define N 100007

using namespace std;

inline int read(){
	int r=0,c=getchar();
	while(c<'0'||c>'9') c=getchar();
	while(c>='0'&&c<='9') r=r*10+c-'0',c=getchar();
	return r;
}

int n,q;
vector<int> G[N];

namespace s1{
	void solve(){
		int x=0;
		for(int i=1;i<=n;i++) if(G[i].size()==n-1) x=i;
		q=read();
		while(q--){
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			vector<int> S,T,p;
			if(s==t) p.push_back(s);
			else if(s==x||t==x) p.push_back(s),p.push_back(t);
			else p.push_back(s),p.push_back(x),p.push_back(t);
			if(ox) S=p;
			else S.push_back(s);
			if(oy) T=p;
			else T.push_back(t);
			auto work=[&](int i,int j){
				int rk=0;
				if(i==x) rk=j==x?1:2;
				else rk=j==i?1:j==x?2:3;
				return rk<=r;
			};
			int ans=0;
			for(int i:S) for(int j:T) ans+=work(i,j);
			printf("%d\n",ans);
		}
	}
}

namespace s2{
	int fa[N],dep[N],idx,dfn[N],num[N],st[20][N];
	void dfs(int u){
		dep[u]=dep[fa[u]]+1,num[dfn[u]=++idx]=u;
		for(int v:G[u]) if(v!=fa[u]) fa[v]=u,dfs(v);
	}
	inline int Min(int x,int y) {return dep[x]<dep[y]?x:y;}
	int lca(int x,int y){
		if(x==y) return x;
		if((x=dfn[x])>(y=dfn[y])) swap(x,y);
		x++;int l=__lg(y-x+1);
		return Min(st[l][x],st[l][y-(1<<l)+1]);
	}
	void solve(){
		dfs(1);
		for(int i=1;i<=n;i++) st[0][i]=fa[num[i]];
		for(int i=1;i<20;i++) for(int j=1;j+(1<<i)-1<=n;j++) st[i][j]=Min(st[i-1][j],st[i-1][j+(1<<i-1)]);
		q=read();
		while(q--){
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			if(!ox&&!oy) printf("%d\n",s==t);
			if(!ox&&oy) puts("1");
			if(ox&&!oy) puts("1");
			if(ox&&oy) printf("%d\n",dep[s]+dep[t]-dep[lca(s,t)]*2+1);
		}
	}
}

namespace s3{
	int fa[N],dep[N],idx,dfn[N],num[N],st[20][N];
	void dfs0(int u){
		dep[u]=dep[fa[u]]+1,num[dfn[u]=++idx]=u;
		for(int v:G[u]) if(v!=fa[u]) fa[v]=u,dfs0(v);
	}
	inline int Min(int x,int y) {return dep[x]<dep[y]?x:y;}
	int lca(int x,int y){
		if(x==y) return x;
		if((x=dfn[x])>(y=dfn[y])) swap(x,y);
		x++;int l=__lg(y-x+1);
		return Min(st[l][x],st[l][y-(1<<l)+1]);
	}
	int f[2007][2007],id[N];
	string s[2007];
	void dfs(int u,int fa){
		if(G[u].size()==!!fa) return s[u]="2",void();
		vector<string> tmp;
		for(int v:G[u]) if(v!=fa) dfs(v,u),tmp.push_back(s[v]);
		sort(tmp.begin(),tmp.end(),greater<string>());
		s[u]="3";
		for(auto t:tmp) s[u]+=t;
		s[u]+="1";
	}
	void solve(){
		dfs0(1);
		for(int i=1;i<=n;i++) st[0][i]=fa[num[i]];
		for(int i=1;i<20;i++) for(int j=1;j+(1<<i)-1<=n;j++) st[i][j]=Min(st[i-1][j],st[i-1][j+(1<<i-1)]);
		for(int i=1;i<=n;i++){
			dfs(i,0);
			iota(id+1,id+n+1,1),sort(id+1,id+n+1,[](int x,int y) {return s[x]>s[y];});
			for(int j=1;j<=n;j++) if(s[id[j]]==s[id[j-1]]) f[i][id[j]]=f[i][id[j-1]]; else f[i][id[j]]=j;
		}
		q=read();
		while(q--){
			int s=read(),t=read(),ox=read(),oy=read(),r=read();
			vector<int> S,T,p;
			int l=lca(s,t),x=s;
			while(dep[x]>dep[l]) p.push_back(x),x=fa[x];
			p.push_back(l),x=t;
			while(dep[x]>dep[l]) p.push_back(x),x=fa[x];
			if(ox) S=p;
			else S.push_back(s);
			if(oy) T=p;
			else T.push_back(t);
			int ans=0;
			for(int i:S) for(int j:T) ans+=f[i][j]<=r;
			printf("%d\n",ans);
		}
	}
}

int main()
{
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	int c=read();n=read();
	for(int i=1,u,v;i<n;i++) u=read(),v=read(),G[u].push_back(v),G[v].push_back(u);
	if(c==1) s1::solve();
	else if(c==2) s2::solve();
	else s3::solve();
	return 0;
}
