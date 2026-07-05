#include<bits/stdc++.h>
using namespace std;
const int N=1005;
int n,m,a[N],b[N],ff[N];
bool ans=0;
void dfs(int step,int l,int r)
{
	if(ans)return;
	//printf("n%d,m%d,step%d,l%d,r%d，当前序列：",n,m,step,l,r);
	for(int i=l;i<=r;i++)
	{
		//printf("%d ",a[i]);
	}
	//printf("\n");
	//printf("当前选择：\n");
	for(int i=1;i<step;i++)
	{
		//printf("%d ",ff[i]);
	}
	//printf("\n");
	if(step==n-m+1)
	{
		for(int i=l;i<=r;i++)
		{
			if(a[i]!=b[i-l+1])return;
		}
		//printf("可行lkdfjljasdljsfdlajsdaf\n");
		ans=1;
		return;
	}
	int ya=a[r],ya2=a[r-1],za=a[l],za2=a[l+1],qq=a[l-1],qh=a[r+1];
	a[l-1]=ya^ya2;
	ff[step]=2;
	dfs(step+1,l-1,r-2);
	if(ans)return;
	a[l-1]=qq;
	a[r+1]=za^za2;
	ff[step]=1;
	dfs(step+1,l+2,r+1);
	if(ans)return;
	a[r+1]=qh;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d%d",&n,&m);
		memset(a,0,sizeof(a));
		memset(b,0,sizeof(b));
		memset(ff,0,sizeof(ff));
		for(int i=1;i<=n;i++)
		{
			scanf("%d",&a[i+200]);
		}
		for(int i=1;i<=m;i++)
		{
			scanf("%d",&b[i]);
		}
		if(m==1)
		{
			int ans=a[201];
			for(int i=202;i<=n+200;i++)
			{
				ans^=a[i];
			}
			if(ans==b[1])
			{
				printf("Yes\n");
				for(int i=1;i<=n-1;i++)printf("1 ");
				printf("\n");
			}
			else
			{
				printf("No\n");
			}
			continue;
		}
		ans=0;
		dfs(1,201,200+n);
		if(ans)
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)
			{
				printf("%d ",ff[i]);
			}
			printf("\n");
		}
		else
		{
			printf("No\n");
		}
	}
	return 0;
}