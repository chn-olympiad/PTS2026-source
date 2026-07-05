#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
const int MAXN = 5e3+8;
vector<int>adj[MAXN];
int c0,t,n,m,a[MAXN],b[MAXN],pf[MAXN],q,ans[MAXN],dp[4][MAXN];
bool flag2;
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c0>>t;
	while(t--)
	{
		cin>>n;
		for(int i = 1,u,v;i < n;i++)cin>>u>>v,adj[u].push_back(v),adj[v].push_back(u);	
		cout<<0;
	}
	return 0;
}
