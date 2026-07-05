#include<iostream>
using namespace std;
int c,t;
int n,m;
int a[300],b[300];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for(int j=1;j<=m;j++)
		{
			cin>>b[j];
		}
		if(m==1)
		{
			int ans=0;
			for(int i=1;i<=n;i++) 
			{
				ans=(ans^a[i]);
			}
			if(ans==b[1])
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)
				{
					cout<<1<<" ";
				}
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
		}
		else
		{
			cout<<"No"<<endl;
		}
	}
	return 0;
}
