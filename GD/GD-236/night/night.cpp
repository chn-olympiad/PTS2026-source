#include<bits/stdc++.h>
using namespace std;
const int N=305;
int c,T;
int a[N],b[N];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		int x1=0,x2=0;
		for(int i=1;i<=n;i++)x1^=a[i];
		for(int i=1;i<=m;i++)x2^=b[i];
		if(x1==x2)
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<1<<' ';
			cout<<'\n';
		}
		else cout<<"No\n";
	}
	return 0;
}
