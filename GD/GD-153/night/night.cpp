#include <iostream>
#include <queue>
#include <cstdio>

using namespace std;

const int N = 255;
int a[N],b[N],n,m,op[N],ans[N];
bool flag = 0;
deque<int>q;

bool Check()
{
	q.clear();
	for(int i = 1;i <= n;i++) q.push_back(a[i]);
	for(int i = 1;i <= n - m;i++)
	{
		int u,v;
		if(op[i] == 1)
		{
			u = q.front();
			q.pop_front();
			v = q.front();
			q.pop_front();
			q.push_back(u^v);
		}
		else
		{
			u = q.back();
			q.pop_back();
			v = q.back();
			q.pop_back();
			q.push_front(u^v);
		}
	}
	for(int i = 1;i <= m;i++)
	{
		if(b[i] != q.front()) return 0;
		q.pop_front();
	}
	return 1;
}

void DFS(int k)
{
	if(k == n - m + 1)
	{
		if(Check())
		{
			flag = 1;
			for(int i = 1;i <= n - m;i++) ans[i] = op[i];
		}
		return;
	}
	if(flag) return;
	op[k] = 1;
	DFS(k + 1);
	op[k] = 2;
	DFS(k + 1);
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i = 1;i <= n;i++) cin>>a[i];
		for(int i = 1;i <= m;i++) cin>>b[i];
		if(c == 3)
		{
			int xsum = 0;
			for(int i = 1;i <= n;i++) xsum^=a[i];
			if(xsum == b[1])
			{
				cout<<"Yes"<<endl;
				for(int i = 1;i <= n - m;i++) cout<<"1 ";
				cout<<endl;
			}
			else cout<<"No"<<endl;
		}
		else
		{
			flag = 0;
			DFS(1);
			if(!flag) cout<<"No"<<endl;
			else
			{
				cout<<"Yes"<<endl;
				for(int i = 1;i <= n - m;i++) cout<<ans[i]<<' ';
				cout<<endl;
			}
		}
	}
	return 0;
}
