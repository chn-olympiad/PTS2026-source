#include<bits/stdc++.h>

using namespace std;

int c,n,m,cnt,dep[100005],Ans[100005],dfn[100005],Top[100005],deg[100005],root,fa[100005],Size[100005],son[100005],sum[400005],lazy[400005];
vector<int>E[100005];
map<int,int>Map[100005];
int f(int x,int y) {
	if(x==y) return 1;
	if(x==root) return 2;
	if(y==root) return 2;
	return 3;
}
void dfs(int x,int Fa) {
	fa[x]=Fa,Size[x]=1,dep[x]=dep[Fa]+1,son[x]=0;
	int maxn=-1;
	for(auto v:E[x]) if(v!=Fa) {
		dfs(v,x),Size[x]+=Size[v];
		if(Size[v]>maxn) maxn=Size[v],son[x]=v;
	}
}
void Dfs(int x,int Fa,int TOP) {
	Top[x]=TOP,dfn[x]=++cnt;
	if(son[x]) Dfs(son[x],x,TOP);
	for(auto v:E[x]) if(v!=Fa&&v!=son[x]) Dfs(v,x,v);
}
void pushup(int u) {
	sum[u]=sum[u*2]+sum[u*2+1];
}
void maketag(int u,int len,int x) {
	lazy[u]+=x,sum[u]+=len*x;
}
void pushdown(int u,int l,int r) {
	int mid=(l+r)>>1;
	maketag(u*2,mid-l+1,lazy[u]),maketag(u*2+1,r-mid,lazy[u]);
	lazy[u]=0;
}
void update(int u,int l,int r,int L,int R,int x) {
	if(l>=L&&r<=R) {
		maketag(u,r-l+1,x);
		return;
	}
	int mid=(l+r)>>1;
	pushdown(u,l,r);
	if(mid>=L) update(u*2,l,mid,L,R,x);
	if(mid+1<=R) update(u*2+1,mid+1,r,L,R,x);
	pushup(u);
}
int query(int u,int l,int r,int L,int R) {
	if(l>=L&&r<=R) return sum[u];
	int mid=(l+r)>>1;
	pushdown(u,l,r);
	if(mid<L) return query(u*2+1,mid+1,r,L,R);
	if(mid+1>R) return query(u*2,l,mid,L,R);
	return query(u*2,l,mid,L,R)+query(u*2+1,mid+1,r,L,R);
}
void Update(int x,int y,int val) {
	while(Top[x]!=Top[y]) {
		if(dep[Top[x]]<dep[Top[y]]) swap(x,y);
		update(1,1,n,dfn[Top[x]],dfn[x],val);
		x=fa[Top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	update(1,1,n,dfn[x],dfn[y],val);
}
int Query(int x,int y) {
	int ans=0;
	while(Top[x]!=Top[y]) {
		if(dep[Top[x]]<dep[Top[y]]) swap(x,y);
		ans+=query(1,1,n,dfn[Top[x]],dfn[x]);
		x=fa[Top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	ans+=query(1,1,n,dfn[x],dfn[y]);
	return ans;
}
void calc(int x) {
	int maxn=-1;
	for(auto v:E[x]) if(Size[son[v]]>maxn) maxn=Size[son[v]],Ans[x]=v;
}
void DFS(int x,int fa) {
	calc(x);
	for(auto v:E[x]) if(v!=fa) {
		Size[x]-=Size[v],Size[v]+=Size[x];
		int Son=son[x],SON=son[v],maxn=-1;
		son[x]=0;
		for(auto D:E[x]) if(D!=v) if(Size[D]>maxn) maxn=Size[D],son[x]=D;
		maxn=-1,son[v]=0;
		for(auto D:E[v]) if(Size[D]>maxn) maxn=Size[D],son[v]=D;
		DFS(v,x),son[x]=Son,son[v]=SON;
		Size[v]-=Size[x],Size[x]+=Size[v];
	}
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++) {
		int x,y;
		cin>>x>>y,E[x].push_back(y),E[y].push_back(x),deg[x]++,deg[y]++;
		Map[x][y]=Map[y][x]=1;
	}
	cin>>m;
	if(c==1) {
		for(int i=1;i<=n;i++) if(deg[i]==n-1) root=i;
		while(m--) {
			int S,T,op,Op,D;
			cin>>S>>T>>op>>Op>>D;
			vector<int>X={S},Y={T};
			if(op==1) {
				if(S!=T) X.push_back(T);
				if(S!=T&&S!=root&&T!=root) X.push_back(root);
			}
			if(Op==1) {
				if(S!=T) Y.push_back(S);
				if(S!=T&&S!=root&&T!=root) Y.push_back(root);
			}
			int ans=0;
			for(auto i:X) for(auto j:Y) ans+=(f(i,j)<=D);
			cout<<ans<<"\n";
		}
		return 0;
	}
	if(c==2) {
		dfs(1,0),Dfs(1,0,1);
		while(m--) {
			int S,T,op,Op,D;
			cin>>S>>T>>op>>Op>>D;
			if(op) Update(S,T,1);
			else Update(S,S,1);
			if(Op) cout<<Query(S,T)<<"\n";
			else cout<<Query(T,T)<<"\n";
			if(op) Update(S,T,-1);
			else Update(S,S,-1);
		}
		return 0;
	}
	if(c==3||c==4) {
		dfs(1,0),DFS(1,0);
		 while(m--) {
			int S,T,op,Op,D;
			cin>>S>>T>>op>>Op>>D;
			if(S==T) {
				cout<<"1\n";
				continue;
			}
			cout<<(T==Ans[S])<<"\n";
		}
		return 0;
	}
	return 0;
}