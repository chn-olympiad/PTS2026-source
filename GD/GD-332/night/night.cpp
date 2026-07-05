#include<cstdio>
#include<cmath>
using namespace std;
const int N=253;
int C,T,n,m,a[N],b[N],ans[N],num[N];
bool bz;
void dfs(int c[],int ln)
{
	if(ln==m)
	{
//		printf("-1\n");
		bool flg=0;
		for(int i=1;i<=m;i++)
		{
			if(c[i]!=b[i])
			{
//				printf("  -1  %d    %d %d\n",i,c[i],b[i]);
				flg=1;
				break;
			}
		}
		if(flg) return;
		bz=1;
		for(int i=1;i<=n-m;i++)
			ans[i]=num[i];
		return;
	}
	int d[N];
	for(int i=3;i<=ln;i++)
		d[i-2]=c[i];
		
//	printf("%d     %d %d  %d\n",ln-1,c[1],c[2],(c[1]^c[2]));
	d[ln-1]=(c[1]^c[2]);
//	for(int i=1;i<=ln-1;i++)
//		printf("%d ",d[i]);
//	printf("\n\n\n\n\n");
	num[n-ln+1]=1;
	dfs(d,ln-1);
	for(int i=1;i<=ln-2;i++)
		d[i+1]=c[i];
	d[1]=(c[ln-1]^c[ln]);
	num[n-ln+1]=2;
	dfs(d,ln-1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)
			scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)
			scanf("%d",&b[i]);
		if(n<m)
		{
			printf("No\n");
			continue;
		}
		if(n<=16)
		{
			bz=0;
			dfs(a,n);
			if(!bz) printf("No\n");
			else
			{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)
					printf("%d ",ans[i]);
				printf("\n");
			}
			continue;
		}
		if(m==1)
		{
			int tmp=0;
			for(int i=1;i<=n;i++)
				tmp=(tmp^a[i]);
			if(tmp!=b[1]) printf("No\n");
			else
			{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)
					printf("1 ");
				printf("\n");
			}
			continue;
		}
		if(m==2)
		{
			int tmp=0;
			for(int i=1;i<=n;i++)
				tmp=(tmp^a[i]);
			for(int i=1;i<=n;i++)
			{
				int sum1=i-1,sum2=n-i;
				if(sum1==sum2) continue;
				if((sum1%2==sum2%2&&abs(sum1-sum2)==2)||(sum1%2!=sum2%2&&abs(sum1-sum2)==1))
				{
					if(sum1<sum2)
					{
						if((tmp^a[i])==b[1]&&a[i]==b[2])
						{
							int nw=2;
							bz=1;
							for(int j=1;j<=n-m;j++)
							{
								ans[j]=nw;
								if(nw==1) nw=2;
								else nw=1;
							}
							break;
						}
					}
					else
					{
						if((tmp^a[i])==b[2]&&a[i]==b[1])
						{
							int nw=1;
							bz=1;
							for(int j=1;j<=n-m;j++)
							{
								ans[j]=nw;
								if(nw==1) nw=2;
								else nw=1;
							}
							break;
						}
					}
				}
			}
			if(!bz) printf("No\n");
			else
			{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)
					printf("%d ",ans[i]);
				printf("\n");
			}
			continue;
		}
	}
	return 0;
}
