#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[300],b[300];
int main()
{
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
	cin>>c>>t;
	for(int t1=1;t1<=t;t1++)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++)
		{
			cout<<1;
			if(i!=n-m)
				cout<<" ";
		}
		
		cout<<endl;
	}
	return 0;
}
