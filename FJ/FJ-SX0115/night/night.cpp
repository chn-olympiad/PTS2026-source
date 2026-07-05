#include<iostream>
using namespace std;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		unsigned long long a[256];
		unsigned long long b[256];
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
		}
		int ans=0;
		if(n==m)
		{
			for(int i=1;i<=n;i++)
			{
				if(a[i]==b[i])
				{
					ans=1;
				}
				else
				{
					ans=0;
					break;
				}
			}
		}
		if(ans==1)
		{
			cout<<"Yes"<<endl;
			cout<<endl;
			continue;
		}
		cout<<"No";
	}
}
