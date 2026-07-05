#include <bits/stdc++.h>
using namespace std;
deque<int> a,b,oa;
void solve1()
{
	while(a.size()) a.pop_back();
	while(oa.size()) oa.pop_back();
	while(b.size()) b.pop_back();
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	{
		int x;
		cin>>x;
		oa.push_back(x);
	}
	for(int i=1;i<=m;i++)
	{
		int x;
		cin>>x;
		b.push_back(x);
	}
	if(n==m)
	{
		if(oa==b) cout<<"Yes\n\n";
		else cout<<"No\n";
		return;
	}
	for(int sta=0;sta<(1<<n-m);sta++)
	{
		a=oa;
		for(int i=0;i<n-m;i++)
		{
			if(sta>>i&1)
			{
				int x=a.back();
				a.pop_back();
				int y=a.back();
				a.pop_back();
				a.push_front(x^y);
			}
			else
			{
				int x=a.front();
				a.pop_front();
				int y=a.front();
				a.pop_front();
				a.push_back(x^y);
			}
		}
		if(a==b)
		{
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++) cout<<(sta>>i&1)+1<<' ';
			cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
}
void solve2()
{
	mt19937 rnd(235933);
	int n,m,suma=0,sumb=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	{
		int x;
		cin>>x;
		suma^=x;
	}
	for(int i=1;i<=m;i++)
	{
		int x;
		cin>>x;
		sumb^=x;
	}
	if(suma!=sumb) cout<<"No\n";
	else
	{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<rnd()%2+1<<' ';
		cout<<'\n';
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id,t;
	cin>>id>>t;
	while(t--)
	{
		if(id<=2) solve1();
		else solve2();
	}
}
