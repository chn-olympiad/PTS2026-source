#include <bits/stdc++.h>
#define mk make_pair
#define fi first
#define se second
using namespace std;
const int N=100005;
int CCC,n,m,mx[N],tr[N*4],f[N][21],dep[N],s[N],t[N],r[N],ans[N],nw[N];
vector<int>g[N];
vector<int>ask[N];
void push_up(int o){
	tr[o]=tr[o*2]+tr[o*2+1];
}
void update(int o,int l,int r,int x,int w){
	if(l==r){
		tr[o]+=w;
		return ;
	}
	int mid=(l+r)/2;
	if(x<=mid)update(o*2,l,mid,x,w);
	else update(o*2+1,mid+1,r,x,w);
	push_up(o);
}
int query(int o,int l,int r,int L,int R){
	if(L>R)return 0;
	if(L<=l&&r<=R){
		return tr[o];
	}
	int mid=(l+r)/2,OO=0;
	if(L<=mid)OO+=query(o*2,l,mid,L,R);
	if(R>mid)OO+=query(o*2+1,mid+1,r,L,R);
	return OO;
}
void dfs1(int u,int fa){
	dep[u]=dep[fa]+1;
	f[u][0]=fa;
	for(int i=1;i<=20;i++){
		f[u][i]=f[f[u][i-1]][i-1];
	}
	for(int v:g[u]){
		if(v==fa)continue;
		dfs1(v,u);
		mx[u]=max(mx[u],max(mx[v],v));
	}
	update(1,0,n,mx[u],1);
}
int LCA(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--){
		if(dep[f[x][i]]>=dep[y]){
			x=f[x][i];
		}
	}
	if(x==y)return x;
	for(int i=20;i>=0;i--){
		if(f[x][i]!=f[y][i]){
			x=f[x][i],y=f[y][i];
		}
	}
	return f[x][0];
}
void dfs2(int u,int fa,int fmx){
	update(1,0,n,mx[u],-1);
	update(1,0,n,max(mx[u],fmx),1);
	nw[u]=max(mx[u],fmx);
	for(int id:ask[u]){
		int x=s[id],y=t[id];
		int z=LCA(x,y),w=query(1,0,n,nw[t[id]]+1,n);
//		cout<<w<<" "<<nw[t[id]]<<" "<<t[id]<<" "<<nw[15]<<" @@@\n";
		for(int i=20;i>=0;i--){
			if(dep[f[x][i]]>dep[z]&&nw[f[x][i]]!=nw[t[id]]){
				x=f[x][i];
			}
		}
		w+=max(0,dep[x]-dep[z]-1);
		if(nw[x]==nw[t[id]])w++;
//		cout<<w<<" "<<x<<" "<<z<<" ###\n";
		for(int i=20;i>=0;i--){
			if(dep[f[y][i]]>dep[z]&&nw[f[y][i]]==nw[t[id]]){
				y=f[y][i];
			}
		}
		w+=max(0,dep[y]-dep[t[id]]);
//		if(t[id]!=z&&nw[z]==nw[t[id]])w++;
		if(w+1<=r[id])ans[id]=1;
//		cout<<x<<" "<<y<<" "<<z<<" "<<w<<" !!!\n";
	}
	update(1,0,n,max(mx[u],fmx),-1);
	
	
	int mx1=fmx,mx2=0;
	for(int v:g[u]){
		if(v==fa)continue;
		int pp=max(mx[v],v);
		if(mx1<=pp)mx2=mx1,mx1=pp;
		else if(mx2<pp)mx2=pp;
	}
	for(int v:g[u]){
		if(v==fa)continue;
		if(mx1==max(mx[v],v)){
			int x=max(mx2,max(fmx,u));
			nw[u]=max(mx2,fmx);
			update(1,0,n,nw[u],1);
			dfs2(v,u,x);
			update(1,0,n,nw[u],-1);
		}else{
			int x=max(mx1,max(fmx,u));
			nw[u]=max(mx1,fmx);
			update(1,0,n,nw[u],1);
			dfs2(v,u,x);
			update(1,0,n,nw[u],-1);
		}
	}
	nw[u]=mx[u];
	update(1,0,n,mx[u],1);
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>CCC;
	cin>>n;
	for(int i=2;i<=n;i++){
		int x,y;
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		int ox,oy;
		cin>>s[i]>>t[i]>>ox>>oy>>r[i];
		ask[s[i]].push_back(i);
	}
	dfs1(1,0);
	for(int i=1;i<=n;i++)nw[i]=mx[i];
	dfs2(1,0,0);
	for(int i=1;i<=m;i++){
		cout<<ans[i]<<"\n";
	}
}
/*
0
23
13 12
18 8
17 15
4 7
17 9
1 11
23 14
23 16
7 21
11 22
19 7
13 20
15 6
5 14
1 23
7 5
10 19
17 8
13 22
20 6
9 3
4 2
1
11 4 0 0 15


1
*/
