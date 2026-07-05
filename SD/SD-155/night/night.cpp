#include <iostream>
#include <cstdio>
#include <cmath>
#include <queue>
#include <vector>
#include <algorithm>
#include <map>
#define ll long long
using namespace std;
ll re();
void wr(ll x);
int csd,T;
int a[300];
int ol[300],ne[300];
int t[300];
int flag,n,m;
bool check(int b)
{
	int l=101,r=n+100;
	for(int i=1;i<=n;i++)
	{
		t[i+100]=ol[i];
	}
	for(int i=1;i<=b;i++)
	{
		if(a[i]==1)
		{
			r++;
			t[r]=t[l] xor t[l+1];
			l+=2;
		}
		if (a[i]==2)
		{
			l--;
			t[l]=t[r] xor t[r-1];
			r-=2;
		}
	}
	for(int i=l;i<=r;i++)
	{
		if(t[i]!=ne[i-l+1]) return 0;
	}
	return 1;
}
void sol(int x,int en)
{
	if(x==en)
	{
		if(check(en))
		{
			flag=1;
			printf("Yes\n");
			for(int i=1;i<=en;i++)
			{
				wr(a[i]);
				putchar(' ');
			}
			putchar('\n');
		}
		return ;
	}
	a[x+1]=1;
	sol(x+1,en);
	if(flag) return ;
	a[x+1]=2;
	sol(x+1,en);
	if(flag) return ;
}
int main()
{
//			return 0;
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	csd=re(),T=re();
	if(csd==1 || csd==2)
	{
		while(T--)
		{
			flag=0;
			n=re(),m=re();
			for(int i=1;i<=n;i++) ol[i]=re();
			for(int i=1;i<=m;i++) ne[i]=re();
			sol(0,n-m);
			if(!flag)
			{
				printf("No\n");
			}
		}
	}
	else if(csd==3)
	{
		while(T--)
		{
			n=re(),m=re();
			for(int i=1;i<=n;i++) ol[i]=re();
			for(int i=1;i<=m;i++) ne[i]=re();
			int tem=0;
			for(int i=1;i<=n;i++) tem=tem xor ol[i];
			if(tem==ne[1])
			{
				printf("Yes\n");
				for(int i=1;i<=n-1;i++)
				{
					wr(1);
					putchar(' ');
				}
				putchar('\n');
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
			printf("No\n");
		}
	}
	return 0;
}

ll re()
{
	ll x=0,f=1;
	char ch=getchar();
	while(ch<'0' || '9'<ch)
	{
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while('0'<=ch && ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
void wr(ll x)
{
	if(x>9)
	{
		wr(x/10);
	}
	putchar(x%10+'0');
}

