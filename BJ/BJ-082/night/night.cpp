#include<bits/stdc++.h>
using namespace std;
const int N=255;
int a[N],b[N],c,t,n,m;
deque<int>q;
int op[N];
bool check()
{
	while(!q.empty())q.pop_back();
	for(int i=1;i<=n;i++)q.push_back(a[i]);
	int x,y;
	for(int i=1;i<=n-m;i++)
	{
		if(op[i]==1)
		{
			x=q.front();
			q.pop_front();
			y=q.front();
			q.pop_front();
			q.push_back(x^y);
		}
		else
		{
			x=q.back();
			q.pop_back();
			y=q.back();
			q.pop_back();
			q.push_front(x^y);
		}
	}
	for(int i=1;i<=m;i++)
	{
		x=q.front();
		q.pop_front();
		if(x!=b[i])return false;
	}
	return true;
}
void solve1()
{
	for(int i=0;i<(1<<(n-m));i++)
	{
		for(int j=1;j<=n-m;j++)op[j]=(((i>>(j-1))&1)+1);
		if(check())
		{
			cout<<"Yes\n";
			for(int j=1;j<=n-m;j++)cout<<op[j]<<' ';
			cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1)
		{
			int x=0;
			for(int i=1;i<=n;i++)x=(x^a[i]);
			if(x==b[1])
			{
				cout<<"Yes\n\n";
			}
			else cout<<"No\n";
			continue;
		}
		if(c<=2)
		{
			solve1();
			continue;
		}
	}
	return 0;
}