#include <bits/stdc++.h>
using namespace std;
int Subid,T,n,m,a[255],b[255];
bool check(int x)
{
	deque<int> q;
	for(int i=1;i<=n;i++) q.push_back(a[i]);
	for(int i=0;i<(n-m);i++)
	{
		if((x>>i)&1)
		{
			int x=q.front();q.pop_front();
			int y=q.front();q.pop_front();
			q.push_back(x^y);
		}
		else
		{
			int x=q.back();q.pop_back();
			int y=q.back();q.pop_back();
			q.push_front(x^y);
		}
	}
	for(int i=1;i<=m;i++)
	{
		if(q.front()!=b[i]) return 0;
		q.pop_front();
	}
	return 1;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&Subid,&T);
	while(T--)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",a+i);
		for(int i=1;i<=m;i++) scanf("%d",b+i);
		if(n==m)
		{
			bool flag=1;
			for(int i=1;i<=n;i++) if(a[i]!=b[i])
			{
				flag=0;
				break;
			}
			if(flag) printf("Yes\n\n");
			else printf("No\n");
			continue;
		}
		if(n-m>16)
		{
			printf("No\n");
			continue;
		}
		bool flag=0;
		int res=0;
		for(int i=0;i<(1<<(n-m));i++) if(check(i))
		{
			flag=1;res=i;
			break;
		}
		if(flag)
		{
			printf("Yes\n");
			for(int i=0;i<n-m;i++) printf("%d ",2-((res>>i)&1));
			printf("\n");
		}
		else printf("No\n");
	}
	return 0;
}