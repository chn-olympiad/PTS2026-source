#include<bits/stdc++.h>
#define ll long long

using namespace std;

const int N = 1e5+5;

struct node{
	int to,nxt;
}e[N<<1];
int c;
int n,m,tot;
int d[N];
int head[N];
int anc[N][21],dep[N];

void add_Edge(int u,int v){
	e[tot].to=v,e[tot].nxt=head[u];
	head[u]=tot++;
}

void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	anc[u][0]=fa;
	for(int i=1;i<=20;i++)
		anc[u][i]=anc[anc[u][i-1]][i-1];
	for(int i=head[u];~i;i=e[i].nxt) {
		int v=e[i].to;
		if(v==fa)continue;
		dfs(v,u);
	}
}

int get_lca(int x,int y) {
	if(dep[x]<dep[y])swap(x,y);
	for(int i=20;i>=0;i--)
		if(dep[anc[x][i]]>=dep[y])x=anc[x][i];
	if(x==y)return x;
	for(int i=20;i>=0;i--)
		if(anc[x][i]!=anc[y][i])x=anc[x][i],y=anc[y][i];
	return anc[x][0];
}
namespace S1 {
	void solve() {
		ll x=1;
		for(int i=1;i<=n;i++)
			if(d[i]!=1)x=i;
		
		for(int i=1;i<=m;i++) {
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t) {
				cout<<1<<"\n";
				continue;
			}
			if(ox==0 && oy==0) {
				if(s==x || t==x){
					if(r>=2)cout<<1<<"\n";
					else cout<<0<<"\n";
				}
				else {
					if(r>=3)cout<<1<<"\n";
					else cout<<0<<"\n";
				}
			}
			else if(ox==0 || oy==0) {
				if(s==x || t==x){
					if(r>=2)cout<<2<<"\n";
					else cout<<1<<"\n";
				}
				else {
					if(r>=3)cout<<3<<"\n";
					else if(r==2)cout<<2<<"\n";
					else cout<<1<<"\n";
				}
			}
			else {
				if(s==x || t==x) {
					if(r>=2)cout<<4<<"\n";
					else cout<<2<<"\n";
				}
				else {
					if(r>=3)cout<<9<<"\n";
					else if(r>=2)cout<<7<<"\n";
					else cout<<3<<"\n";
				}
			}
		}
	}
}
namespace S2 {
	void solve() {
		for(int i=1;i<=m;i++) {
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t){
				cout<<1<<"\n";
				continue;
			}
			int p=dep[s]+dep[t]-2*dep[get_lca(s,t)];
			if(ox==0 && oy==0)cout<<0<<'\n';
			else if(ox==0 || oy==0)cout<<1<<"\n";
			else cout<<p+1<<"\n";
		}
	}
}
namespace S3 {
	const int M = 2e3+5;
	
	struct node{
		int u;
		int siz;
		vector<int> b;
	};
	struct cmp {
		bool operator()(node x,node y)const {
			for(int i=1;i<=min(x.siz,y.siz);i++){
				if(x.b[i]!=y.b[i])return x.b[i]>y.b[i];
			}
			return x.siz>y.siz;
		}
	};
	int tot,len;
	int a[M][M],du[M],f[M],t[M],id[M];
	vector<int> lst,c[M];
	priority_queue<node,vector<node>,cmp> q;
	
	bool cmp1(int x,int y){
		return t[x]>t[y];
	}
	void DFS(int u,int fa){
		f[u]=fa;
		
		for(int i=head[u];~i;i=e[i].nxt) {
			int v=e[i].to;
			if(v==fa)continue;
			DFS(v,u);
		}
	}
	void solve() {
		for(int x=1;x<=n;x++) {
			lst.clear();
			for(int i=1;i<=n;i++) 
				du[i]=d[i],id[i]=i;
			
			DFS(x,0);
			du[x]++;
			tot=1;
			for(int i=1;i<=n;i++) 
				if(d[i]==1 && i!=x)
					c[i]=lst,t[i]=1,q.push((node){i,0,lst});
			
			while(!q.empty()) {
				int u=q.top().u;
				q.pop();
				if(c[u]!=lst)tot++;
				t[u]=tot;
				du[f[u]]--;
				
				if(x==u)continue;
				c[f[u]].push_back(tot);
				if(du[f[u]]==1) {
					q.push((node){f[u],(int)c[f[u]].size(),c[f[u]]});
					du[f[u]]=-1;
				}
			}
			sort(id+1,id+n+1,cmp1);
			
			int lst=0;
			for(int i=1;i<=n;i++){
				if(t[i-1]==t[i])a[x][id[i]]=lst;
				else lst=i,a[x][id[i]]=i;
			}
//			for(int j=1;j<=n;j++)
//				cout<<a[x][j]<<" \n"[j==n];
		}
		
		for(int i=1;i<=m;i++) {
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			cout<<(a[s][t]<=r)<<"\n";
		}
	}
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	memset(head,-1,sizeof(head));
	cin>>c;
	cin>>n;
	
	for(int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		add_Edge(u,v);
		add_Edge(v,u);
		d[u]++,d[v]++;
	}
	
	cin>>m;
	dfs(1,0);
	
	if(c==1)S1::solve();
	else if(c==2)S2::solve();
	else if(c>=5 && c<=8)S3::solve();
	return 0;
}
