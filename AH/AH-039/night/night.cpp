#include <bits/stdc++.h>
#define int long long
using namespace std;
const int maxn = 1010;
int c, n, m, a[maxn], b[maxn], q[maxn], h, t;
bool check()
{
	for(int i=1;i<=m;i++)
		if(b[i]!=q[h+i-1])
			return false;
	return true;
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T;
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		if(n==m)
		{
			bool f = 1;
			for(int i=1;i<=m;i++)
				if(a[i]!=b[i])
					f = 0;
			if(f) cout<<"Yes"<<endl<<endl;
			else cout<<"No"<<endl;
			continue;
		}
		if(c<=2)
		{
			bool f = 1;
			for(int i=0;i<(1<<(n-m));i++)
			{
				h = t = maxn/2;
				for(int j=1;j<=n;j++)
					q[t++] = a[j];
				for(int j=0;j<n-m;j++)
				{
					if(i&(1<<j))
					{
						q[h-1] = q[t-1]^q[t-2];
						h--;t-=2;
					}
					else
					{
						q[t] = q[h]^q[h+1];
						h+=2;t++;
					}
				}
				if(check())
				{
					cout<<"Yes"<<endl;
					for(int j=0;j<n-m;j++)
					{
						if(i&(1<<j))
							cout<<"2 ";
						else
							cout<<"1 ";
					}
					cout<<endl;
					f = 0;
					break;
				}
			}
			if(f)
				cout<<"No"<<endl;
		}
		else if(c==3)
		{
			int res = 0;
			for(int i=1;i<=n;i++)
				res ^= a[i];
			if(res==b[1])
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<n;i++)
					cout<<"1 ";
				cout<<endl;
			}
			else
				cout<<"No"<<endl;
		}
		else
		{
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++)
				cout<<"1 ";
			cout<<endl;
		}
	}
	return 0;
}
