#include<bits/stdc++.h>
using namespace std;
#define int long long
#define DEBUG cout<<"_------------_"<<endl;
vector<int>ans;
int n,m;
bool isending=false;
deque<int>a;
deque<int>b;
void print(deque<int>xx)
{
	deque<int>c=xx;
	while(!c.empty())
	{
		cout<<c.front()<<" ";
		c.pop_front();
	}
	cout<<"\n";
}
void dfs(int cz)//czcs
{
	if(isending)
	{
		return;
	}
	if(cz==n-m)
	{
//		print(a);
//		a.pop_front();
//		print(a);
		deque<int>ta,tb;
		ta=a;
		tb=b;
		while(!ta.empty()&&!tb.empty())
		{
			if(ta.front()!=tb.front())
			{
				return;
			}
			ta.pop_front();
			tb.pop_front();
		}
		if(!ta.empty())
		{
			return;
		}
		else
		{
			cout<<"Yes\n";
			for(int i=0;i<ans.size();++i)
			{
				cout<<ans[i]<<" ";
			}
			cout<<"\n";
			isending=true;
		}
	}
	else
	{

		int la1=a.front();
		a.pop_front();
		int la2=a.front();
		a.pop_front();
		a.push_back((la1^la2));
		ans.push_back(1);
		dfs(cz+1);
		a.pop_back();
		a.push_front(la2);
		a.push_front(la1);
		ans.pop_back();
		
		ans.push_back(2);
		la1=a.back();
		a.pop_back();
		la2=a.back();
		a.pop_back();
		a.push_front((la1^la2));
		dfs(cz+1);
		a.pop_front();
		a.push_back(la2); 
		a.push_back(la1); 
		ans.pop_back();
	}
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--)
	{
		while(!a.empty())
		{
			a.pop_back();
		}
		while(!b.empty())
		{
			b.pop_back();
		}
		isending=false;
		ans.clear();
		cin>>n>>m;
		for(int i=1;i<=n;++i)
		{
			int x;
			cin>>x;
			a.push_back(x);
		}
		for(int i=1;i<=m;++i)
		{
			int x;
			cin>>x;
			b.push_back(x);
		}
		dfs(0);
		if(!isending)
		{
			cout<<"No\n";
		}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
