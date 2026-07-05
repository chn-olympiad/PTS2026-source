#include <bits/stdc++.h>
using namespace std;
const int N=255;
int CID,T,n,m,a[N],b[N];
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>CID>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		int x=0;
		for(int i=1;i<=n;i++) x^=a[i];
		if(x==b[1])
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"1 ";
			cout<<"\n";
		}
		else cout<<"No\n";
	}
	return 0;
}
