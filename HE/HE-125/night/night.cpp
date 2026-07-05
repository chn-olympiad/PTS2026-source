#include<bits/stdc++.h>
using namespace std;
const int MOD=998244353;
const int N=255;
int c,T,n,m;
int a[N],b[N],now[N];
bool f;
bool check()
{
	deque<int> q;
	q.clear();
	for(int i=1;i<=n;i++)
		q.push_back(a[i]);
	for(int i=1;i<=n-m;i++)
	{
		if(now[i]==1)
		{
			int x=q.front();
			q.pop_front();
			int y=q.front();
			q.pop_front();
			q.push_back(x^y);
		}
		else
		{
			int x=q.back();
			q.pop_back();
			int y=q.back();
			q.pop_back();
			q.push_front(x^y);
		}
	}
	for(int i=1;i<=m;i++)
	{
		if(q.front()!=b[i])
			return false;
		q.pop_front();
	}
	return true;
}
void dfs(int t)
{
	if(f)
		return;
	if(t>=n-m)
	{
		if(check())
		{
			printf("Yes\n");
			for(int i=1;i<=t;i++)
				printf("%d ",now[i]);
			printf("\n");
			f=true;
		}
		return;
	}
	now[t+1]=1;
	dfs(t+1);
	now[t+1]=2;
	dfs(t+1); 
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)
			scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)
			scanf("%d",&b[i]);
		f=false;
		if(n==1)
		{
			printf("No\n");
			continue;
		}
		if(n==m)
		{
			bool flag=true;
			for(int i=1;i<=n;i++)
				if(a[i]!=b[i])
					flag=false;
			if(flag)
				printf("Yes\n\n");
			else
				printf("No\n");
			continue;
		}
		dfs(0);
		if(!f)
			printf("No\n");
	}
	return 0;
}
