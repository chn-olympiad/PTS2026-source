#include<bits/stdc++.h>
#define ll long long
#define INF 0x3f3f3f3f
#define LINF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int N=2e3+9,M=1e5+9;
struct edge{
	int next,to;
}e[N<<1];
int head[N],cnt;
inline void add(int u,int v){
	e[++cnt].next=head[u];
	e[cnt].to=v;
	head[u]=cnt;
}

int n,m,a[N];
int c;
vector<int> p[N];
bitset<N> vis;
short cmp[N][N];
bool check(int z,int t){
	if(cmp[z][t]!=-1) return cmp[z][t];
	if(vis[z]||vis[t]){
		if(vis[z]&&vis[t]){
			cmp[z][t]=0;
			return 0;
		}
		if(vis[z]){
			cmp[z][t]=0;
			return 0;
		}
		cmp[z][t]=1;
		return 1;
	}
	for(int i=0;i<min(p[z].size(),p[t].size());i++){
		if(check(p[z][i],p[t][i])){
			cmp[z][t]=1;
			return 1;
		}
		if(check(p[t][i],p[z][i])){
			cmp[z][t]=0;
			return 0;
		}
	}
	if(p[z].size()>p[t].size()){
		cmp[z][t]=1;
		return 1;
	}
	cmp[z][t]=0;
	return 0;
}
void dfs(int u,int fa){
	p[u].clear();
	for(int i=head[u];i;i=e[i].next){
		int v=e[i].to;
		if(v==fa) continue;
		dfs(v,u);
		p[u].push_back(v);
		for(auto j : p[v]){
			p[u].push_back(j);
		}
	}
	if(p[u].size()==0) vis[u]=1;
}
void dfs1(int u,int fa){
	for(int i=head[u];i;i=e[i].next){
		int v=e[i].to;
		if(v==fa) continue;
		dfs1(v,u);
	}
	sort(p[u].begin(),p[u].end(),check);
//	cout<<u<<" :\n";
//	for(auto i : p[u]){
//		cout<<i<<" ";
//	}
//	cout<<"\n";
}
struct qu{
	int s,t,ox,oy,r,id;
	bool operator <(const qu &x){
		return s<x.s;
	}
}q[M];
int ans[M];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>c>>n;
	int u,v;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	cin>>m;
	int s,t,ox,oy,r;
	for(int i=1;i<=m;i++){
		cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
		q[i].id=i;
	}
	sort(q+1,q+1+m);
	for(int i=1;i<=m;i++){
//		cin>>s>>t>>ox>>oy>>r;
		//f(s,t)
		if(q[i].s!=q[i-1].s){
			vis.reset();
			memset(cmp,-1,sizeof(cmp));
			dfs(q[i].s,q[i].s);
			dfs1(q[i].s,q[i].s);
		}
		int cnt=0;
		for(int j=1;j<=n;j++){
			if(check(j,q[i].t)){
				cnt++;
				if(cnt+1>q[i].r) break;
			}
		}
//		cout<<cnt<<"\n";
		if(cnt+1<=q[i].r){
			ans[q[i].id]=1;
		}else{
			ans[q[i].id]=0;
		}
//		cout<<"=============================================\n";
	}
	for(int i=1;i<=m;i++){
		cout<<ans[i]<<"\n";
	}
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/
