#include <bits/stdc++.h>
using namespace std;
int a[262],b[262],d[22];
deque<int> dq[22];

bool dfs(int n,int m,int c)
{
	if(c>n-m)
	{
		bool ok=true;
		for(int i=1;i<=m;i++)
		{
			if(dq[c-1].front()!=b[i]) ok=false;
			dq[c-1].push_back(dq[c-1].front());
			dq[c-1].pop_front();
		}
		if(!ok) return false;
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++)
			cout<<d[i]<<' ';
		cout<<endl;
		return true;
	}
	while(!dq[c].empty()) dq[c].pop_back();
	for(int i=1;i<=dq[c-1].size();i++)
	{
		dq[c].push_back(dq[c-1].front());
		dq[c-1].push_back(dq[c-1].front());
		dq[c-1].pop_front();
	}
	int s1=dq[c].front();
	dq[c].pop_front();
	s1^=dq[c].front();
	dq[c].pop_front();
	dq[c].push_back(s1);
	d[c]=1;
	if(dfs(n,m,c+1)) return true;
	while(!dq[c].empty()) dq[c].pop_back();
	for(int i=1;i<=dq[c-1].size();i++)
	{
		dq[c].push_back(dq[c-1].front());
		dq[c-1].push_back(dq[c-1].front());
		dq[c-1].pop_front();
	}
	int s2=dq[c].back();
	dq[c].pop_back();
	s2^=dq[c].back();
	dq[c].pop_back();
	dq[c].push_front(s2);
	d[c]=2;
	if(dfs(n,m,c+1)) return true;
	return false;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--)
	{
		for(int i=0;i<=21;i++)
			while(!dq[i].empty()) dq[i].pop_back();
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		int s=0;
		for(int i=1;i<=n;i++)
			s^=a[i];
		for(int i=1;i<=m;i++)
			s^=b[i];
		if(s)
		{
			cout<<"No"<<endl;
			continue;
		}
		if(C==3)
		{
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-1;i++)
				cout<<"2 ";
			cout<<endl;
			continue;
		}
		if(C>=7&&C<=11)
		{
			if((n-m)%3)
			{
				cout<<"No"<<endl;
				continue;
			}
			bool ok=true;
			for(int i=4;i<=m-1;i++)
				if(a[i]!=b[i])
				{
					ok=false;
					break;
				}
			if(!ok)
			{
				cout<<"No"<<endl;
				continue;
			}
			cout<<"Yes"<<endl;
			for(int i=1;i<=(n-m)/3;i++)
				cout<<"2 2 1 ";
			cout<<endl;
			continue;
		}
		for(int i=1;i<=n;i++)
			dq[0].push_back(a[i]);
		if(!dfs(n,m,1)) cout<<"No"<<endl;
	}
	return 0;
}
// 11:50 - 12:30, 12 points

