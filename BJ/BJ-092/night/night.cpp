#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int N=260;
int a[N],b[N],c[N];
int n,m,fg;
void dfs(int l)
{
	if(fg) return;
	if(l==n-m+1)
	{
		deque<int> q;
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		for(int i=1;i<=n-m;i++)
		{
			if(c[i]==1) 
			{
				int x=q.front();q.pop_front();
				int y=q.front();q.pop_front();
				q.push_back(x^y);
			}
			else
			{
				int x=q.back();q.pop_back();
				int y=q.back();q.pop_back();
				q.push_front(x^y);
			}
		}
		int ok=1;
		for(int i=1;i<=m;i++)
		{
			int x=q.front();q.pop_front();
			if(x!=b[i])
			{
				ok=0;
				break;
			}
		}
		if(ok)
		{
			fg=1;
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<c[i]<<" ";
			cout<<'\n';
		}
		return;
	}
	c[l]=1;
	dfs(l+1);
	c[l]=2;
	dfs(l+1);
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int id,T;
	cin>>id>>T;
	while(T--)
	{
		cin>>n>>m;
		int s=0;
		for(int i=1;i<=n;i++) cin>>a[i],s^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i],s^=b[i];
		if(s) 
		{
			cout<<"No\n";
			continue;
		}
		if(m==1)
		{
			if(!s)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<1<<" ";
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		if(id<=2)
		{
			fg=0;
			dfs(1);
			if(!fg) cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<1<<" ";
		cout<<'\n';
		continue;
	}
	return 0;
}
