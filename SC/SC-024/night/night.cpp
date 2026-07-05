#include<bits/stdc++.h>
using namespace std;

namespace visual
{
	void print(deque<int>&que)
	{
		for(auto x:que)
		{
			if(x==-1)cout<<"***** ";
			else
			{
				for(int i=0;i<31;i++)
				{
					if((x>>i)&1)cout<<(char){i+'a'};
				}
				cout<<' ';
			}
		}
		cout<<endl;
	}
	void solve()
	{
		int n,m;
		cin>>n>>m;
		deque<int>que;
//		for(int i=-1;i<n;i++)
//		{
//			if(i==-1)que.push_back(-1);
//			else que.push_back(1<<i);
//		}
		for(int i=0;i<n;i++)que.push_back(1<<i);
		que.push_back(-1);
		for(int i=n;i<n+m;i++)que.push_back(1<<i);
		print(que);
		char op;
		vector<deque<int>>pool;
		while(que.size())
		{
			cin>>op;
			if(op=='1'||op=='2')
			{
				if(que.size()==1)
				{
					cout<<"Can not operate any more!"<<endl;
					continue;
				}
				pool.push_back(que);
				if(op=='1'){
					int x=que.front();
					que.pop_front();
					int y=que.front();
					que.pop_front();
					if(x==-1||y==-1)
					{
						cout<<"Wrong Operate!"<<endl;
						que=pool.back();
						pool.pop_back();
						continue;
					}
					que.push_back(x^y);
				}
				else
				{
					int x=que.back();
					que.pop_back();
					int y=que.back();
					que.pop_back();
					if(x==-1||y==-1)
					{
						cout<<"Wrong Operate!"<<endl;
						que=pool.back();
						pool.pop_back();
						continue;
					}
					que.push_front(x^y);
				}
			}
			else
			{
				if(pool.size()){
					que=pool.back();
					pool.pop_back();
				}
			}
			print(que);
		}
	}
}

/*
操作元件 1 2、1 1 2

1 2：将同边下一个和异边下一个绑定

1 1 2：将当前和自己边上 3 个绑定

两边距离 >=2 可做，<=2 则特判后当作一边没有做。

获得 B，C 性质所有分。记得封装方便 D 性质可能的使用。

C 性质循环位移，还考虑自家能到对面去的划分（2+3i/段），接在 full 段之后

// 总结：自家结合，先左后右
*/

namespace force
{
	void solve()
	{
		int n,m;
		cin>>n>>m;
		deque<int>a(n),b(m);
		for(auto &x:a)cin>>x;
		for(auto &x:b)cin>>x;
		vector<int>ansop;
		bool ck=0;
		function<void(vector<int>)>dfs=[&](vector<int>op)
		{
			if(a.size()==b.size())
			{
				if(a==b)ansop=op,ck=1;
				return ;
			}
			deque<int>ori=a;
			int x=a.front();
			a.pop_front();
			int y=a.front();
			a.pop_front();
			a.push_back(x^y);
			op.push_back(1);
			dfs(op);
			op.pop_back();
			a=ori;
			x=a.back();
			a.pop_back();
			y=a.back();
			a.pop_back();
			a.push_front(x^y);
			op.push_back(2);
			dfs(op);
			a=ori;
		};
		dfs(vector<int>());
		if(ck)
		{
			cout<<"Yes\n";
			for(auto x:ansop)cout<<x<<' ';
			cout<<endl;
		}
		else
		{
			cout<<"No\n";
		}
	}
}

bool ckabxor()
{
	int n,m;
	cin>>n>>m;
	int xorx=0,xory=0;
	for(int i=1;i<=n;i++)
	{
		int x;
		cin>>x;
		xorx^=x;
	}
	for(int i=1;i<=m;i++)
	{
		int x;
		cin>>x;
		xory^=x;
	}
	if(xorx==xory)
	{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
		{
			cout<<1<<' ';
		}
		cout<<endl;
	}
	else
	{
		cout<<"No\n";
	}
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		if(c<=2)force::solve();
		else{
			ckabxor();
		}
	}
}