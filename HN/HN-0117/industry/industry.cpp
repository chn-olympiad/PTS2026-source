#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,l,r,k) for(int i=l;i<=r;i+=k)
#define rrep(i,r,l,k) for(int i=r;i>=l;i-=k)
#define loop(i,s,e,n) for(int i=s;i!=e;i=n)
void init()
{
}
constexpr int N=1e5+5;
vector<int>edge[N];
void solve(int tid)
{
	int n;
	cin>>n;
	rep(i,1,n-1,1)
	{
		int u,v;
		cin>>u>>v;
		edge[u].emplace_back(v);
		edge[v].emplace_back(u);
	}
	int m;
	for(cin>>m;m--;)
	{
		int x,y,ox,oy,k;
		cin>>x>>y>>ox>>oy>>k;
	}
	while(1);
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int id,T;
	cin>>id>>T;
	while(T--)solve(id);
}
//2025 day2 recall 2026 day1 recollector
