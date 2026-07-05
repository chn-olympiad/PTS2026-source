#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int N=1e5+5;

int c,n,m,fa[N],dep[N],jp[N][18],f[2010][2010],g[2010][2010]; // 当根不在两点子树内时，i 是否 > j
vector<int> e[N];

void dfs(int u){
	for (auto j:e[u])
		if (j^fa[u])
			fa[j]=u,dep[j]=dep[u]+1,dfs(j);
}

int lca(int u,int v){
	if (u==v) return u;
	if (f[u][v]) return f[u][v];
	if (dep[u]<dep[v]) swap(u,v);
	return f[u][v]=lca(fa[u],v);
}

int dis(int u,int v){
	return dep[u]+dep[v]-2*dep[lca(u,v)];
}

bool onpath(int x,int u,int v){
	return dis(u,x)+dis(v,x)==dis(u,v);
}

bool G(int u,int v){ // u != v; return whether u > v
	if (~g[u][v])
		return g[u][v]; 
	vector<int> s1,s2;
	for (auto j:e[u])
		if (!onpath(j,u,v))
			s1.push_back(j);
	for (auto j:e[v])
		if (!onpath(j,u,v))
			s2.push_back(j);
	sort(s1.begin(),s1.end(),G),sort(s2.begin(),s2.end(),G);
	for (int i=0;i<min(s1.size(),s2.size());i++)
		if (G(s1[i],s2[i]))
			return g[u][v]=1;
		else if (G(s2[i],s1[i]))
			return g[u][v]=0;
	return g[u][v]=s1.size()>s2.size();
}

bool rtG(int x,int u,int v){ // root = x; return whether u > v
	if (u==v)
		return 0;
	if (onpath(u,x,v))
		return 1;
	if (onpath(v,x,u))
		return 0;
	return G(u,v); 
}

void sub1(){
	int rt=1;
	while (e[rt].size()!=n-1)
		rt++;
	while (m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if (s==t){
			cout<<"1\n";
			continue;
		}
		if (!ox&&!oy){ 
			int v[2][2]={{3,2},{2,1}};
			cout<<(v[s==rt][t==rt]<=r)<<"\n";
		}
		else if (!ox||!oy){
			int c1,c2,c3;
			if (s!=rt&&t!=rt)
				c1=1,c2=1,c3=1;
			else if (s!=rt||t!=rt)
				c1=1,c2=1,c3=0;
			else
				c1=1,c2=0,c3=0;
			cout<<((1<=r)*c1+(2<=r)*c2+(3<=r)*c3)<<"\n";
		}
		else{
			int c1,c2,c3;
			if (s!=rt&&t!=rt)
				c1=3,c2=4,c3=2;
			else if (s!=rt||t!=rt)
				c1=2,c2=2,c3=0;
			else
				c1=1,c2=0,c3=0;
			cout<<((1<=r)*c1+(2<=r)*c2+(3<=r)*c3)<<"\n";
		}
	}
}

int Lca(int u,int v){
	if (dep[u]<dep[v])
		swap(u,v);
	for (int i=17;~i;i--)
		if (jp[u][i]&&dep[jp[u][i]]>=dep[v])
			u=jp[u][i];
	if (u==v) return u;
	for (int i=17;~i;i--)
		if (jp[u][i]^jp[v][i])
			u=jp[u][i],v=jp[v][i];
	return fa[u];
}

int Dis(int u,int v){
	return dep[u]+dep[v]-2*dep[Lca(u,v)];
}

void sub2(){
	for (int i=1;i<=n;i++)
		jp[i][0]=fa[i];
	for (int j=1;j<18;j++)
		for (int i=1;i<=n;i++)
			jp[i][j]=jp[jp[i][j-1]][j-1];
	while (m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if (s==t)
			cout<<"1\n";
		else if (!ox&&!oy)
			cout<<"0\n";
		else if (!ox||!oy)
			cout<<"1\n";
		else
			cout<<Dis(s,t)+1<<"\n";
	}
}

int main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>c>>n;
	for (int i=1,u,v;i<n;i++)
		cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
	cin>>m;
	dfs(1);
	if (c==1){
		sub1();
		return 0;
	}
	if (c==2){
		sub2();
		return 0;
	}
	for (int i=1;i<=n;i++)
		for (int j=1;j<=n;j++)
			g[i][j]=-1;
	while (m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int v=1;
		for (int i=1;i<=n;i++)
			v+=rtG(s,i,t);
		cout<<(v<=r)<<"\n";
	}
	return 0;
}
