#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define up(i,j,k,l) for(int i=j;i<=k;i+=l)
#define down(i,j,k,l) for(int i=j;i>=k;i-=l)
using namespace std;
const int N=1e5+10;
int n,m;
vector<int> g[N];
int f[N];
int dfs(int u,int fq)
{
	if((int)g[u].size()==1 && fq!=0){
		return 1;
	}
	int res=0;
	for(auto v:g[u]){
		if(v!=fq){
			res+=dfs(v,u);
		}
	}
	f[u]=res;
	return res;
}
void addg_edge(int u,int v)
{
	g[u].push_back(v);
	return;
}
void solve()
{
	cin>>n;
	up(i,1,n,1){
		g[i].clear();
	}
	int u,v;
	up(i,1,n-1,1){
		cin>>u>>v;
		addg_edge(u,v);
		addg_edge(v,u);
	}
	cin>>m;
	int s,t,ox,oy,r,ct;
	up(i,1,m,1){
		cin>>s>>t>>ox>>oy>>r; 
		dfs(t,0);
		ct=1;
		up(j,1,n,1){
			ct+=f[s]>f[j];	
		}
		cout<<(ct<=r)<<endl;
	} 
	return;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c,_=1;
	cin>>c>>_;
	up(i,1,_,1){
		solve();
	}
	return 0;
}


