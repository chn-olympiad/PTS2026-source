/*
∑¿Œ±±Í ∂£∫JZOI-zhw ^_^
*/
#include<bits/stdc++.h>
using namespace std;
const int N=300;
int n,m,b[N];
deque<int> q,a;
bool fl=0;
void dfs(int len)
{
	if(len==m)
	{
		for(int i=1;i<=m;i++)
		{
			if(a[i-1]!=b[i]) return ;
		}
		fl=1;
		return ;
	}
	int s0,s1;
	
	q.push_back(1);
	s0=a.front();
	a.pop_front();
	s1=a.front();
	a.pop_front();
	a.push_back(s0^s1);
	dfs(len-1);
	if(fl) return ;
	a.push_front(s1);
	a.push_front(s0);
	a.pop_back();
	q.pop_back();
	
	q.push_back(2);
	s0=a.back();
	a.pop_back();
	s1=a.back();
	a.pop_back();
	a.push_front(s0^s1);
	dfs(len-1);
	if(fl) return ;
	a.push_back(s1);
	a.push_back(s0);
	a.pop_front();
	q.pop_back();
	return ;
}
void solve()
{
	cin>>n>>m;
	a.clear();
	q.clear();
	for(int i=1;i<=n;i++)
	{
		int x;
		cin>>x;
		a.push_back(x);
	}
	for(int j=1;j<=m;j++) cin>>b[j];
	if(n<m)
	{
		cout<<"No\n";
		return ;
	}
	fl=0;
	dfs(n);
	if(fl)
	{
		cout<<"Yes\n";
		for(int i:q) cout<<i<<" ";
		cout<<"\n";
	}
	else cout<<"No\n";
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--) solve();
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
