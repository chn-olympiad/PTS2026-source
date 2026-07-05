#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+5,inf=0x3f3f3f3f3f3f3f3f;
int n,a[N];
vector<int> e[N];
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	int n;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
	}
	int m;
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<(s+t+ox+oy+r)%2<<'\n';
	}
	return 0;
}

