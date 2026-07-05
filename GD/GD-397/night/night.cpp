#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t,n,m,a[N],b[N];
int opt[N],dpd;
void dfs(int k)
{
	if(k>n-m)
	{
		deque<int> q;
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		for(int i=1;i<=n-m;i++)
		{
			if(opt[i]==1)
			{
				int u1=q.front();q.pop_front();
				int u2=q.front();q.pop_front();
				q.push_back(u1^u2);
			}
			else
			{
				int u1=q.back();q.pop_back();
				int u2=q.back();q.pop_back();
				q.push_front(u1^u2);
			}
		 } 
		 int pd=1;
		 for(int i=1;i<=m;i++) 
		 {
		 	if(q.front()!=b[i]){pd=0;break;}
		 	q.pop_front();
		  } 
		if(pd) 
		{
			puts("Yes");
			dpd=1;
			for(int i=1;i<=n-m;i++) printf("%d ",opt[i]);
			puts("");
		}
		return;
	}
	opt[k]=1,dfs(k+1);
	if(dpd) return;
	opt[k]=2,dfs(k+1);
 } 
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(c<=2)
		{
			dpd=0,dfs(1);
			if(!dpd) puts("No");
		}
	}
	return 0;
}
