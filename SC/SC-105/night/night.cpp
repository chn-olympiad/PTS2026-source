#include<bits/stdc++.h>
using namespace std;
long long c,t,n,m,a[302],b[302];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--)
	{
		scanf("%lld%lld",&n,&m);
		a[0]=b[0]=0;
		for(int i=1;i<=n;++i)
		{
			scanf("%lld",&a[i]);
			a[0]^=a[i];
		}
		for(int i=1;i<=m;++i)
		{
			scanf("%lld",&b[i]);
			b[0]^=b[i];
		}
		if(a[0]!=b[0])
		{
			printf("No\n");
			continue;
		}
		else
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;++i)
			{
				printf("1 ");
			}
			putchar('\n');
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}