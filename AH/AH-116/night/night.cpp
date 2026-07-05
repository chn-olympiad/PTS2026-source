#include<bits/stdc++.h>
using namespace std;
int a[255],b[255],n,m,a1[255],a2[255];
set<int> aq,ah;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		bool flag=false;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i],a1[i]=a1[i-1]^a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		for(int i=n;i>=1;i--)a2[i]=a2[i+1]^a[i];
		if(m==1&&a1[n]==b[1])
		{
			cout<<"Yes"<<endl;
			for(int i=1;i<n;i++)cout<<1<<" ";
			cout<<endl;
		}
		if(m==2)
		{
			for(int i=1;i<=n;i++)
			{
				for(int j=i;j<=n;j++)
				{
					if((a1[j]^a1[i-1])==b[1]||(a1[j]^a1[i-1])==b[1])flag=true;
				}
			}
			if(flag)
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<n;i++)cout<<1<<" ";
				cout<<endl;
			}
			
		}
		if(flag==false)cout<<"No"<<endl;
	}
	return 0;
}
//   QAQ   QAQ
