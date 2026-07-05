#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t,n,m;
int a[N],b[N],op[N];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		bool flag=0;
		if(n==m)
		{
			for(int i=1;i<=n;i++) if(a[i]!=b[i]) flag=1;
			if(flag) cout<<"No\n";
			else cout<<"Yes\n";
			continue;
		}
		int xor1=0,xor2=0;
		for(int i=1;i<=n;i++) xor1^=a[i];
		for(int i=1;i<=m;i++) xor2^=b[i];
		if(xor1!=xor2) 
		{
			cout<<"No\n";
			continue;
		}
		flag=0;
		for(int i=0;i<(1<<(n-m));i++)
		{
			for(int j=0;j<n-m;j++)
			{
				if((i>>j)&1) op[j+1]=2;
				else op[j+1]=1;
			}
			deque<int> q;
			for(int j=1;j<=n;j++) q.push_back(a[j]);
			for(int j=1;j<=n-m;j++)
			{
				if(op[j]==1)
				{
					int x=q.front();
					q.pop_front();
					int y=q.front();
					q.pop_front();
					q.push_back(x^y);
				}
				else if(op[j]==2)
				{
					int x=q.back();
					q.pop_back();
					int y=q.back();
					q.pop_back();
					q.push_front(x^y);
				}
			}
			if(q.size()!=m) continue;
			bool fl=0;
			for(int j=1;j<=m;j++)
			{
				int x=q.front();
				q.pop_front();
				if(x!=b[j])
				{
					fl=1;
					break;
				}
			}
			if(!fl)
			{
				cout<<"Yes\n";
				for(int j=1;j<=n-m;j++) cout<<op[j]<<' ';
				cout<<endl;
				flag=1;
				break;
 			}
		}
		if(!flag) cout<<"No\n";
	}
	return 0;
}

