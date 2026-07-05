#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=1e6+10;
ll s,T,n,m,o,t;
ll a[N],b[N],c[N],d[N];
void dfs(ll now)
{
	if(now==n-m)
	{
		ll l=n+1,r=2*n;
		for(ll i=l;i<=r;i++)
		{
			d[i]=a[i];
		}
		for(ll i=1;i<=now;i++)
		{
			if(c[i]==1)
			{
				l+=2,r++;
				d[r]=d[l-1]^d[l-2];
			}
			else
			{
				l-=1,r-=2;
				d[l]=d[r+1]^d[r+2];
			}
		}
		for(ll i=l;i<=r;i++)
		{
			if(d[i]!=b[i-l+1])
			{
				return ;
			}
		}
		t=1;
		return ;
	}
	for(ll i=1;i<=2&&!t;i++)
	{
		c[now+1]=i;
		dfs(now+1);
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&s,&T);
	if(s<=2||(s>=17&&s<=19))
	{
		while(T--)
		{
			t=0;
			scanf("%lld%lld",&n,&m);
			for(ll i=n+1;i<=n*2;i++)
			{
				scanf("%lld",&a[i]);
			}
			for(ll i=1;i<=m;i++)
			{
				scanf("%lld",&b[i]);
			}
			dfs(0);
			if(t)
			{
				printf("Yes\n");
				for(ll i=1;i<=n-m;i++)
				{
					printf("%lld ",c[i]);
				}
				printf("\n");				
			}
			else
			{
				printf("No\n");
			}
		}		
	}	
	else
	{
		while(T--)
		{
			t=0;
			scanf("%lld%lld",&n,&m);
			for(ll i=1;i<=n;i++)
			{
				scanf("%lld",&o);
				t^=o;
			}
			scanf("%lld",&o);
			if(t==o)
			{
				printf("Yes\n");
				for(ll i=1;i<=n-m;i++)
				{
					printf("1 ");
				}
				printf("\n");
			}
			else
			{
				printf("No\n");
			}
		}
	}
	return 0;
}
