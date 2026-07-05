//SN-0058 zhouyiran 
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=300;
int c, T, n, m, a[maxn], b[maxn];
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
		}
		if(n<=16)
		{
			deque<int> q;
			for(int i=1;i<=n;i++)
			{
				q.push_back(a[i]);
			}
			vector<int> ans;
			bool fl=0;
			for(int i=0;i<(1<<(n-m));i++)
			{
				while(q.size()) q.pop_back();
				for(int j=1;j<=n;j++)
				{
					q.push_back(a[j]);
				}
				vector<int> vec;
				for(int j=0;j<n-m;j++)
				{
					if(i>>j&1) 
					{
						int t1=q.back();
						q.pop_back();
						int t2=q.back();
						q.pop_back();
						q.push_front((t1^t2));
						vec.push_back(2);
					} 
					else
					{
						int t1=q.front();
						q.pop_front();
						int t2=q.front();
						q.pop_front();
						q.push_back((t1^t2));
						vec.push_back(1);
					}
				}
				bool flag=0;
				int cnt=1;
				while(q.size())
				{
					int x=q.front();
					q.pop_front();
					if(x!=b[cnt]) 
					{
						flag=1;
						break;
					}
					cnt++;
				}
				if(flag==0)
				{
					ans=vec;
					fl=1;
					break;
				}
			}
			if(fl) cout<<"Yes"<<"\n";
			else cout<<"No"<<"\n";
			if(fl)
			{
				for(int i:ans) cout<<i<<" ";
				cout<<"\n";
			}
			continue;
		}
		if(c==3)
		{
			int sum=0;
			for(int i=1;i<=n;i++)
			{
				sum^=a[i];
			}
			if(sum!=b[1])
			{
				cout<<"No"<<"\n";
				continue;
			}
			cout<<"Yes"<<"\n";
			for(int i=1;i<n;i++)
			{
				cout<<1<<" ";
			}
			cout<<"\n";
			continue;
		}
	}
	return 0;
}
