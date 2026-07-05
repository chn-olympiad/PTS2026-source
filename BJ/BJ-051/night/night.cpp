#include<bits/stdc++.h>
using namespace std;
deque<int> q;
int a[110],b[110];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		int n,m,i,j,f2=0;
		cin>>n>>m;
		for(i=1;i<=n;i++)
			cin>>a[i];
		for(j=1;j<=m;j++)
			cin>>b[i];
		int z=0;
		for(i=1;i<=n;i++)
			z^=a[i];
		if(c==3)
		{
			if(z==b[1])
			{
				cout<<"Yes"<<'\n';
				for(i=1;i<n;i++)
					cout<<1<<" ";
			}
			else
				cout<<"No";
			cout<<'\n';
		}
		int l=(1<<(n-m));
		for(i=0;i<l;i++)
		{
			q.clear();
			for(j=1;j<=n;j++)
				q.push_back(a[j]);
			for(j=0;j<(n-m);j++)
			{
				if(i&(1<<j))
				{
					int x=q.front();
					q.pop_front();
					int y=q.front();
					q.pop_front();
					q.push_back(x^y);
				}
				else
				{
					int x=q.back();
					q.pop_back();
					int y=q.back();
					q.pop_back();
					q.push_front(x^y);
				}
				int f=1;
				for(j=1;j<=m;j++)
				{
					int x=q.front();
					q.pop_front();
					if(x!=b[i])
					{
						f=0;
						break;
					}
				}
				if(f)
				{
					f2=i;
					break;
				}
			}
		}
		if(f2)
		{
			cout<<"Yes"<<'\n';
			for(i=1;i<=n-m;i++)
			{
				cout<<((f2>>(i-1))&1)+1<<" ";
			}
			cout<<'\n';
		}
		else
			cout<<"No"<<'\n';
	}
	return 0;
}
