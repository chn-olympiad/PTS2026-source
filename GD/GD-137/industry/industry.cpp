#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int MAXN=1e5+5;
int c,n,m,u,v,s,t,ox,oy,r; 
int h[MAXN],siz[MAXN];
struct Edge{ 
	int v,nxt;
} e[MAXN*2];
int head[MAXN],tot;
void e_add(int a,int b) 
{ 
	e[++tot].v=b;
	e[tot].nxt=head[a];
	head[a]=tot;
} 
void dfs(int x,int fa) 
{ 
	siz[x]=1;
	h[x]=h[fa]+1;
	for(int i=head[x];i;i=e[i].nxt) 
	{ 
		int v=e[i].v;
		if(v==fa) continue;
		dfs(v,x);
		siz[x]+=siz[v];
	} 
} 
int main() 
{ 
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;++i) 
	{ 
		cin>>u>>v;
		e_add(u,v);
		e_add(v,u);
	} 
	cin>>m;
	dfs(1,0);
	for(int i=1;i<=m;++i) 
	{ 
		cin>>s>>t>>ox>>oy>>r;
		if(h[t]-h[s]<r) cout<<"1\n";
		else cout<<"0\n";
	} 

	return 0;
} 
