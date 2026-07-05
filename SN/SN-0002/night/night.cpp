//SN-0002 lishujia xiantieyizhongguojihezuoxuexiao
#include<bits/stdc++.h>
using namespace std;
const int N=255;
int C,t,n,m,a[N],b[N],c[N],flag=0;
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&t);
	while(t--)
	{
		int sum=0;
		flag=0;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)scanf("%d",a+i),sum^=a[i];
		for(int i=1;i<=m;i++)scanf("%d",b+i);
		if(m==1)
		{
			if(sum==b[1])
			{
				printf("Yes\n");
				for(int i=1;i<n;i++)printf("1 ");
				putchar('\n');
			}
			else printf("No\n");
		}
		else
		{
			for(int i=0;i<(1<<n-m);i++)
			{
				int l=n+1,r=2*n;
				for(int j=1;j<=n;j++)c[j+n]=a[j];
				for(int j=0;j<n-m;j++)
					if((i>>j)&1)c[l-1]=c[r-1]^c[r],l--,r-=2;
					else c[r+1]=c[l]^c[l+1],l+=2,r++;
				int sb=0;
				for(int j=l;j<=r;j++)
					if(c[j]!=b[j-l+1])
					{
						sb=1;
						break;
					}
				if(sb)continue;
				flag=1;
				printf("Yes\n");
				for(int j=0;j<n-m;j++)
					if((i>>j)&1)printf("2 ");
					else printf("1 ");
				putchar('\n');
				break;
			}
			if(!flag)printf("No\n");
		}
	}
	return 0;
}

