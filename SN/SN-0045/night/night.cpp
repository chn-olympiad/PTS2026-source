#include<cstdio>
using namespace std;
const int N=255;
int ct,T,n,m,c[N],a[N],b[N],d[N],sum[N],fl,id[N];
void check()
{
	for(int i=1;i<=n;i++) d[i+n]=a[i];
	int l=n+1,r=n*2;
	for(int i=1;i<=n-m;i++)
	{
		if(c[i]==1) l+=2,d[++r]=d[l-1]^d[l-2];
		else r-=2,d[--l]=d[r+1]^d[r+2];
	}
	for(int i=1;i<=m;i++)
	{
		if(d[l+i-1]!=b[i]) return;
	}
	fl=1;
	printf("Yes\n");
	for(int i=1;i<=n-m;i++) printf("%d ",c[i]);
	printf("\n");
}
void dfs(int x)
{
	if(x==n-m+1)
	{
		check();
		return;
	}
	c[x]=1;
	dfs(x+1);
	if(fl) return;
	c[x]=2;
	dfs(x+1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&ct,&T);
	while(T--)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)
		{
			scanf("%d",&a[i]);
//			printf("%d ",a[i]);
			sum[i]=sum[i-1]^a[i];
		}
//		printf("\n");
		int x=0;
		for(int i=1;i<=m;i++)
		{
			scanf("%d",&b[i]);
//			printf("%d ",b[i]);
			x^=b[i];
		}
		if(x!=sum[n])
		{
			printf("No\n");
			continue;
		}
		if(m==1)
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("1");
			printf("\n");
			continue;
		}
		if(ct<=2)
		{
			fl=0;
			dfs(1);
			if(!fl) printf("No\n");
			continue;
		}
	}
	return 0;
}
