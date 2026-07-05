#include <bits/stdc++.h>
using namespace std;

int c,t,n,m;
int a[200010],b[200010];
int op[200010],tmp[200010];
bool flag=0;
deque<int> q;
bool check()
{
	while(!q.empty()) q.pop_front();
	for(int i=1;i<=n;i++) q.push_back(a[i]);
	for(int i=1;i<=n-m;i++)
	{
		if(op[i]==1)
		{
			int x1=q.front();q.pop_front();
			int x2=q.front();q.pop_front();
			q.push_back(x1^x2);
		}
		else
		{
			int x1=q.back();q.pop_back();
			int x2=q.back();q.pop_back();
			q.push_front(x1^x2);
		}
	} 
	for(int i=1;i<=m;i++)
	{
		tmp[i]=q.front();q.pop_front();
	}
	for(int i=1;i<=m;i++)
	{
		if(tmp[i]!=b[i]) return false; 
	}
	return true;
}
void dfs(int u,int c)
{
	if(u==c+1)
	{
		if(check()) flag=1;
		return;
	}
	op[u]=1;
	dfs(u+1,c);
	if(flag) return;
	op[u]=2;
	dfs(u+1,c);
	if(flag) return;
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)
	{
		flag=0;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(m==1)
		{
			int sum=a[1];
			for(int i=2;i<=n;i++) sum^=a[i];
			if(sum!=b[1])
			{
				puts("No");
				continue;
			}
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("1 ");puts("");
		} 
		dfs(1,n-m);
		if(!flag) puts("No");
		else
		{
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("%d ",op[i]);puts("");
		}
		flag=0;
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
//我该在哪里停留，我问我自己
//自己的问题自己问 
