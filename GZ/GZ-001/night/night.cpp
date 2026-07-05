//GZ-001 遵义市第四中学 安睿峰
#include<bits/stdc++.h>
using namespace std;
int c,t,n,m;
long long a[260],b[260],p[260];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)  cin>>a[i];
		for(int i=1;i<=m;i++)  cin>>b[i];
    	long long x=a[1];
		for(int i=2;i<=n;i++)  x^=a[i];
		if(x==b[1])
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)  cout<<1<<" ";
		}
		else  cout<<"No\n";
	}
	return 0;
}
