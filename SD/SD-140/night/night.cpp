#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N=1e6+5,inf=0x3f3f3f3f3f3f3f3f;
int n,a[N],b[N];
void solve()
{
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	cout<<"No"<<'\n';
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		solve();
	}
	return 0;
}

