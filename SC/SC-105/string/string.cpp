#include<bits/stdc++.h>
using namespace std;
long long c,t,n,k,str[220];
long long minn;
void read()
{
	int l=0;
	char ch=getchar();
	while(ch!='0'&&ch!='1')
	{
		ch=getchar();
	}
	while(ch=='0'||ch=='1')
	{
		str[++l]=ch-'0';
		ch=getchar();
	}
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--)
	{
		scanf("%lld%lld",&n,&k);
		read();
		if(!str[1])
		{
			minn=(n+2LL)*(n-1LL)/2LL;
			if(minn>k||n==1)
			{
				printf("Impossible\n");
				continue;
			}
			for(int i=0;i<n;++i)
			{
				putchar('0');
			}
			k-=minn;
			if(k>=n-1)
			{
				if(!(k%(n-1)))
				{
					while(k>=n-1)
					{
						putchar('0');
						k=k-n+1;
					}
				}
				else
				{
					long long x=k/(n-1),y=k%(n-1),ml=0x3f3f3f3f3f,l=0,ls,jl;
					jl=x;
					for(int i=x;i>=0;--i)
					{
						l=i;
						ls=y;
						while(ls)
						{
							++l;
							for(int j=1;j<n&&ls>=j;++j)
							{
								++l;
								ls-=j;
							}
						}
						if(l<ml)
						{
							ml=l;
							jl=i;
						}
						y=y+n-1;
					}
					for(int i=1;i<=jl;++i)
					{
						putchar('0');
						k=k-n+1;
					}
					while(k)
					{
						putchar('1');
						for(int i=1;i<n&&k>=i;++i)
						{
							putchar('0');
							k-=i;
						}
					}
				}
			}
			else
			{
				while(k)
				{
					putchar('1');
					for(int i=1;i<n&&k>=i;++i)
					{
						putchar('0');
						k-=i;
					}
				}
			}
			putchar('\n');
		}
	}
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}