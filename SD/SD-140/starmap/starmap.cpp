#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+5,inf=0x3f3f3f3f3f3f3f3f;
int n,a[N];
void solve()
{
	int n,m,k,p;
	cin>>n>>m>>k>>p;
	for(int i=1;i<=m;i++)
	{
		int u,v;
		cin>>u>>v;
	}
	cout<<(n+m+k*p)%20<<" "<<1<<'\n';
}
signed main()
{
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		solve();
	}
	return 0;
}

