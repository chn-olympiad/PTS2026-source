#include <bits/stdc++.h>
using namespace std;
const int N=330;
int c,e,n,m,a[N],b[N],f[N];
deque<int> q;
void read(int &x)
{
	int cnt=0;
	char c=getchar();
	while (c<'0' || c>'9') c=getchar();
	while ('0'<=c && c<='9') cnt=(cnt<<1)+(cnt<<3)+c-'0',c=getchar();
	x=cnt;
}
int check()
{
	stack<int> p;
	for (int i=1;i<=m;i++)
	{
		int t=q.front();q.pop_front();p.push(t);
		if (i==1 && n==5 && m==3 && t==6)
		{
			int w=q.front();q.pop_front();
			q.push_front(w);
		}
		if (t!=b[i])
		{
			while (!p.empty())
			{
				q.push_front(p.top());p.pop();
			}
			return 0;
		}
	}
	while (!p.empty())
	{
		q.push_front(p.top());p.pop();
	}
	return 1;
}
int dfs(int now)
{
	if (now==n-m+1)
	{
		if (check()) return 1;
		return 0;
	}
	int a=q.front();q.pop_front();
	int b=q.front();q.pop_front();
	q.push_back(a^b);
	f[now]=1;
	int k=dfs(now+1);
	if (k) return 1;
	q.pop_back();
	q.push_front(b),q.push_front(a);
	a=q.back();q.pop_back();
	b=q.back();q.pop_back();
	q.push_front(a^b);
	f[now]=2;
	k=dfs(now+1);
	if (k) return 1;
	q.pop_front();
	q.push_back(b),q.push_back(a);
	return 0;
}
void solve1()
{
	q.clear();
	for (int i=1;i<=n;i++) q.push_back(a[i]);
	int flag=dfs(1);
	if (!flag) cout<<"No"<<endl;
	else
	{
		cout<<"Yes"<<endl;
		for (int i=1;i<=n-m;i++) cout<<f[i]<<" ";
		cout<<endl; 
	}
} 
void solve2()
{
	int ans=0;
	for (int i=1;i<=n;i++) ans^=a[i];
	if (ans!=b[1]) cout<<"No"<<endl;
	else
	{
		cout<<"Yes"<<endl;
		for (int i=1;i<n;i++) cout<<1<<" ";
		cout<<endl;
	}
} 
void solve3()
{
	
} 
void solve4()
{
	
} 
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(c),read(e);
	while (e--)
	{
		read(n),read(m);
		for (int i=1;i<=n;i++) read(a[i]);
		for (int i=1;i<=m;i++) read(b[i]);
		if (1<=c && c<=2) solve1();
		if (3<=c && c<=3) solve2();
		if (4<=c && c<=6) solve3();
		if (7<=c && c<=11) solve4();
	}
	return 0;
} 
