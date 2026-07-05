#include<bits/stdc++.h>
using namespace std;
int c,t,n,m;
map<deque<int>,bool> vis;
deque<int> a,b;
bool flag = false;
void dfs(deque<int> now)
{
	if(flag) return;
	if(vis[now]) return;
	vis[now] = true;
	if(now.size() == m)
	{
		flag = true;
		for(int i = 1; i <= m; i++)
		{
			if(now[i-1] != b[i-1])
			{
				flag = false;
			}
		}
		return;
	}
	deque<int> tmp1 = now,tmp2 = now;
	int x = now[0],y = now[1];
	tmp1.pop_front();
	tmp1.pop_front();
	tmp1.push_back(x^y);
	dfs(tmp1);
	x = tmp2.back();
	tmp2.pop_back();
	y = tmp2.back();
	tmp2.pop_back();
	tmp2.push_front(x^y);
	dfs(tmp2); 
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >> c >> t;
	while(t--)
	{
		cin >> n >> m;
		if(c == 3)
		{
			int sum = 0,y;
			for(int i = 1; i <= n; i++)
			{
				int x;
				cin >> x;
				sum ^= x;
			}
			cin >> y;
			if(sum == y) cout << "Yes\n\n";
			else cout << "No\n";
			continue;
		}
		a.clear();
		b.clear();
		for(int i = 1; i <= n; i++)
		{
			int x;
			cin >> x;
			a.push_back(x);
		}
		for(int i = 1; i <= m; i++)
		{
			int x;
			cin >> x;
			b.push_back(x);
		}
		flag = false;
		dfs(a);
		if(flag) cout << "Yes\n\n";
		else cout << "No\n";
	}
	return 0;
}
