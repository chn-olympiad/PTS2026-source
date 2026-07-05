#include<bits/stdc++.h>
using namespace std;
const int M=255;
int c,t,n,m,a[M],b[M],x,y,sz,fl;deque<int> q;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	std::ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;x=0;
		for(int i=1;i<=n;++i)cin>>a[i],x^=a[i];
		for(int i=1;i<=m;++i)cin>>b[i],x^=b[i];
		if(n<=16)
		{
			sz=(1<<(n-m))-1;fl=0;
			for(int i=0;i<=sz;++i)
			{
				while(!q.empty())q.pop_front();
				for(int j=1;j<=n;++j)q.push_back(a[j]);
				for(int j=0;j<n-m;++j)
					if((i>>j)&1)
					{
						x=q.front();q.pop_front();
						y=q.front();q.pop_front();
						q.push_back(x^y);
					}
					else
					{
						x=q.back();q.pop_back();
						y=q.back();q.pop_back();
						q.push_front(x^y);
					}
				fl=1;
				for(int j=1;j<=m;++j)if(b[j]!=q[j-1]){fl=0;break;}
				if(fl)
				{
					cout<<"Yes\n";
					for(int j=0;j<(n-m);++j)
						if((i>>j)&1)cout<<"1 ";
						else cout<<"2 ";
					cout<<'\n';
					break;
				}
			}
			if(!fl)cout<<"No\n";
			continue;
		}
		else if(x)
		{
			cout<<"No\n";
			continue;
		}
		else if(m==1)
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;++i)cout<<"1 ";
			cout<<'\n';
			continue;
		}
//		else if(m==2)
		else
		{
			fl=0;
			while(!q.empty())q.pop_front();
			for(int i=1;i<=n;++i)q.push_back(a[i]);
			for(int i=1;i<=n-m;++i)
			{
				x=q.back();q.pop_back();
				y=q.back();q.pop_back();
				q.push_front(x^y);
			}
			fl=1;
			for(int i=1;i<=m;++i)if(b[i]!=q[i-1]){fl=0;break;}
			if(fl)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;++i)cout<<"2 ";
				cout<<'\n';
				continue;
			}
			while(!q.empty())q.pop_front();
			for(int i=1;i<=n;++i)q.push_back(a[i]);
			for(int i=1;i<=n-m;++i)
			{
				x=q.front();q.pop_front();
				y=q.front();q.pop_front();
				q.push_back(x^y);
			}
			fl=1;
			for(int i=1;i<=m;++i)if(b[i]!=q[i-1]){fl=0;break;}
			if(fl)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;++i)cout<<"1 ";
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
//		else
//		{
//			if(!x)
//			{
//				cout<<"Yes\n";
//				for(int i=1;i<=n-m;++i)cout<<"1 ";
//				cout<<'\n';
//			}
//			else cout<<"No\n";
//		}
	}
	return 0;
}
