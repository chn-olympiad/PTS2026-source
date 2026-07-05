#include<bits/stdc++.h>
using namespace std;
const int N = 300;
int c,t,n,m;
bool op = 0;
int a[N],b[N];
deque<int> q;
vector<int> his;
void dfs()
{
	if(op) return;
	if((int)q.size() == m)
	{
		for(int i = 0;i < m;i++)
		{
			if(q[i] != b[i+1])
			{
				return;
			}
		}
		cout << "Yes" << '\n';
		for(auto i : his)
		{
			cout << i << ' ';
		}
		cout << '\n';
		op = 1;
		return;
	}
	int x1,x2;
	x1 = q.front();
	q.pop_front();
	x2 = q.front();
	q.pop_front();
	q.push_back(x1^x2);
	his.push_back(1);
	dfs();
	q.pop_back();
	his.pop_back();
	q.push_front(x2);
	q.push_front(x1);
	if(op) return;
	x1 = q.back();
	q.pop_back();
	x2 = q.back();
	q.pop_back();
	q.push_front(x1^x2);
	his.push_back(2);
	dfs();
	q.pop_front();
	his.pop_back();
	q.push_back(x2);
	q.push_back(x1);
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> c >> t;
	while(t--)
	{
		op = 0;
		q.clear();
		cin >> n >> m;
		for(int i = 1;i <= n;i++) 
		{
			cin >> a[i];
			q.push_back(a[i]);
		}
		for(int i = 1;i <= m;i++) cin >> b[i];
		if(c == 1 || c == 2)
		{
			//n-m
			dfs();
			if(!op) cout << "No" << '\n';
		}
		else if(c == 3)
		{
			int num = a[1];
			for(int i = 2;i <= n;i++)
			{
				num ^= a[i];
			}
			if(num == b[1])
			{
				cout << "Yes" << '\n';
				for(int i = 1;i <= n-m;i++)
				{
					cout << 1 << ' ';
				}
				cout << '\n';
			}
			else
			{
				cout << "No" << '\n';
			}
		}
	}
	return 0;
}

