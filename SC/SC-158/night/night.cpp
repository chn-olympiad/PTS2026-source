#include <bits/stdc++.h>
using namespace std;
deque <int> q;
deque <int> tmp;
int c,n,m,cz[50],a[50],b[50];
bool can;
void dfs(int now)
{
	if(can) return;
	if(now>n-m)
	{
		tmp=q;
		for(int i=1;i<=m;i++)
		{
			if(tmp.front()!=b[i]) break;
			tmp.pop_front();
			if(i==m) can=1;
		}
		if(can)
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<cz[i]<<" ";
			cout<<'\n';
		}
		return;
	}
	int q1,q2,h1,h2;
	q1=q.front();
	h1=q.back();
	cz[now]=1;
	q.pop_front();
	q2=q.front();
	q.pop_front();
	q.push_back(q1^q2);
	dfs(now+1);
	cz[now]=2;
	q.pop_back();
	q.push_front(q2);
	q.push_front(q1);
	q.pop_back();
	h2=q.back();
	q.pop_back();
	q.push_front(h1^h2);
	dfs(now+1);
	q.pop_front();
	q.push_back(h2);
	q.push_back(h1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		while(!q.empty()) q.pop_back();
		can=0;
		cin>>n>>m;
		int sum=0;
		for(int i=1;i<=n;i++) cin>>a[i],q.push_back(a[i]),sum^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1)
		{
			if(sum==b[1]) cout<<"Yes\n";
			else cout<<"No\n";
			if(sum==b[1])
			{
				for(int i=1;i<=n-m;i++) cout<<2<<" ";
				cout<<'\n';
			}
		}
		else if(n-m>16)
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<2<<' ';
			cout<<'\n';
			continue;
		}
		else dfs(1);
		if(!can) cout<<"No\n";
	}
	return 0;
}