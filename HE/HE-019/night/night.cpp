#include<bits/stdc++.h>
using namespace std;
const int N=255;
int a[N],b[N];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	if(c>=1&&c<=2)
	{
		while(T--)
		{
			int n,m;
			cin>>n>>m;
			deque<int> q;
			for(int i=0;i<n;i++)
			{
				cin>>a[i];
			}
			for(int i=0;i<m;i++)
				cin>>b[i];
			bool flag1=0;
			for(int i=0;i<(1<<n-m);i++)
			{
				q.clear();
				for(int i=0;i<n;i++) q.push_back(a[i]);
				for(int j=0;j<n-m;j++)
				{
					if(i>>j&1)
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
				}
				bool flag=1;
				for(int j=0;j<m;j++)
				{
					flag&=(q[j]==b[j]);
				}
				if(flag)
				{
					flag1=1;
					cout<<"Yes\n";
					for(int j=0;j<n-m;j++)
						cout<<(i>>j&1?1:2)<<' ';//<<b[i]<<' '<<q[i]<<endl;
					cout<<'\n';
					break;
				}
			}
			if(!flag1)
				cout<<"No\n";
		}
	}
	else if(c==3)
	{
		while(T--)
		{
			int n,m;
			cin>>n>>m;
			int sum=0;
			for(int i=0;i<n;i++)
			{
				cin>>a[i];
				sum^=a[i];
			}
			for(int i=0;i<m;i++) cin>>b[i];
			if(sum==b[0])
			{
				cout<<"Yes\n";
				for(int i=1;i<n;i++)
					cout<<1<<' ';
				cout<<'\n';
			}
			else
			{
				cout<<"No\n";
			}
		}
	}
}
