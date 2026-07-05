#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,xx;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		xx=0;
		for(int i=1;i<=n;i++)
		{
			int x;
			cin>>x;
			xx^=x;
		}
		int y;
		for(int i=1;i<=m;i++)	cin>>y;
		if(xx==y)
		{
			cout<<"Yes\n";
			for(int i=1;i<n;i++)	cout<<1;
			cout<<endl;
		}
		else	cout<<"No\n";
	}
	return 0;
}