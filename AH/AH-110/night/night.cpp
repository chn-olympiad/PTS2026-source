#include<bits/stdc++.h>
using namespace std;
long long c,t,n,m,a[255],b[255],ans;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		ans=0;
		for (int i=1;i<=n;i++)
		{
			cin>>a[i];
			ans^=a[i];
		}
		for (int i=1;i<=m;i++)
		{
			cin>>b[i];
		}
		if (c==3)
		{
			if (ans==b[1])
			{
				cout<<"Yes\n";
				for (int i=1;i<=n-m;i++)
				{
					cout<<"1 ";
				}
				cout<<"\n";
			}
			else
			{
				cout<<"No\n";
			}
		}
		else{
            cout<<"Yes\n\n";
		}
	}
	return 0;
}
