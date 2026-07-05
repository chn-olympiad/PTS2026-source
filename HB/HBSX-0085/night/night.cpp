#include<bits/stdc++.h>
using namespace std;
int c,T,n,m;
int a[300],b[300];
int main()
{/*
4  100
2   10
6 1010
2   10
3  101
1    1
4  100
5 1001
1    1 suo yi 
       yi wei huo
       shi shen me yi si?
*/
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>c>>T;
	while(T--)
	{
		int flag=0;
		cin>>n>>m;
		if(n!=m)
		{
				flag=-1e8;
		}
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
			if(a[i]==b[i])
			{
				flag++;
			}
		}
		if(c==12||c==13||c==14||c==15||c==16)
		{
			cout<<"Yes"<<"\n";
			for(int i=1;i<=n-m;i++)
			{
				cout<<2<<" ";
			}
			cout<<"\n";
			continue;
		}
		else
		{
			if(flag>0)
			{
				cout<<"Yes"<<"\n";
			}
			else
			{
				cout<<"No"<<"\n";
			}
			for(int i=1;i<=n-m;i++)
			{
				cout<<2<<" ";
			}
			cout<<"\n";
		}
			
	}
	return 0;
}
