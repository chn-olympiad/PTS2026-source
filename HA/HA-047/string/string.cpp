#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=1e6+10;
ll s,T,n,m,k,t,ans;
char a[N],b[N];
void dfs(ll now,ll o)
{
	if(now==o)
	{
		ans=0;
		bool w=0;
		for(ll i=1;i<=o-n+1;i++)
		{
			w=0;
			for(ll j=i;j<i+n;j++)
			{
				if(b[j]!=a[j-i+1])
				{
					w=1;
					break;
				}
			}
			if(!w)
			{
				break;
			}
		}
		if(w)
		{
			return ;
		}
		for(ll i=1;i<=o;i++)
		{
			for(ll j=i;j<=min(o,i+n-1);j++)
			{
				if(b[j]<a[j-i+1])
				{
					ans+=o-j+1;
					break;
				}
				else if(b[j]>a[j-i+1])
				{
					break;
				}
				else if(j!=i+n-1)
				{
					ans++;
				}
			}
		}
		if(ans==k)
		{
			m=o;
			t=1;
		}
		return ;
	}
	for(ll i='0';i<='1'&&!t;i++)
	{
		b[now+1]=i;
		dfs(now+1,o);
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&s,&T);
	if(s<=3)
	{
		while(T--)
		{
			t=0;
			scanf("%lld%lld%s",&n,&k,a+1);
			for(ll i=n;i<=15&&!t;i++)
			{
				dfs(0,i);
			}
			if(!t)
			{
				printf("Impossible\n");
			}
			else
			{
				for(ll i=1;i<=m;i++)
				{
					printf("%c",b[i]);
				}
				printf("\n");
			}
		}
	}	
	return 0;
}
