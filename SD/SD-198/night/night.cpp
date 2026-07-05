#include<bits/stdc++.h>
using namespace std;
int _C_,n,m;
deque<int>ta,tb;
void check(deque<int>a)
{
	while(a.size())cout<<a.front()<<' ',a.pop_front();
	cout<<'\n';
}
bool dfs(int c,vector<int>op,deque<int>a,deque<int>b)
{
	if(c==n-m+1)
	{
		while(a.size())
		{
			if(a.front()!=b.front())return 0;
			a.pop_front(),b.pop_front();
		}
		cout<<"Yes\n";
		for(auto v:op)cout<<v<<' ';
		return 1;
	}
	int fi=a.front();
	a.pop_front();
	int se=a.front();
	a.pop_front();
	a.push_back(fi^se);
	op.push_back(1);
	if(dfs(c+1,op,a,b))return 1;
	a.push_front(se);
	a.push_front(fi);
	a.pop_back();
	fi=a.back();
	a.pop_back();
	se=a.back();
	a.pop_back();
	a.push_front(fi^se);
	op[c-1]=2;
	if(dfs(c+1,op,a,b))return 1;
	return 0;
}
void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	{
		int tmp;
		cin>>tmp;
		ta.push_back(tmp);
	}
	for(int i=1;i<=m;i++)
	{
		int tmp;
		cin>>tmp;
		tb.push_back(tmp);
	}
	if(m==1)
	{
		int sum=0;
		while(ta.size())sum^=ta.front(),ta.pop_front();
		if(sum==tb.front())
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-1;i++)cout<<1<<' ';
		}
		else cout<<"No";
	}
	else if(!dfs(1,vector<int>(),ta,tb))cout<<"No";
	cout<<'\n';
	ta.clear();
	tb.clear();
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int _T_;
	cin>>_C_>>_T_;
	while(_T_--)solve();
	return 0;
}
