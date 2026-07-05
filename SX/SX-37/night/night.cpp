#include<bits/stdc++.h>
using namespace std;
int a[1000],b[1000],h[1000],m,n,p[40],x,s[40];
void sc()
{
	if(x==0)
	{
		x=1;
		printf("Yes\n");
		for(int i=1;i<=n-m;i++)
		{
			printf("%d ",s[i]);
		}
		printf("\n");
	}
	return;
}
void dfs(int l,int r,int d)
{
	if(x==1)
	{
		return;
	}
	if(d==n-m+1)
	{
		for(int i=l;i<=r;i++)
		{
			if(h[i]!=b[i-l+1])
			{
				return;
			}
		}
		sc();
		return;
	}
	int e,f;
	e=h[l];f=h[l+1];h[r+1]=h[l]^h[l+1];s[d]=1;
	dfs(l+2,r+1,d+1);
	h[l]=e;h[l+1]=f;
	e=h[r-1];f=h[r];h[l-1]=h[r-1]^h[r];s[d]=2;
	dfs(l-1,r-2,d+1);
	h[r-1]=e;h[r]=f;
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t,s1,s2;
	p[0]=1;
	for(int i=1;i<=30;i++)
	{
		p[i]=p[i-1]*2;
	}
	scanf("%d %d",&c,&t);
	while(t>0)
	{
		t--;
		s1=0;
		s2=0;
		scanf("%d %d",&n,&m);
		for(int i=1;i<=n;i++)
		{
			scanf("%d",&a[i+300]);
			s1=s1^a[i+300];
		}
		for(int i=1;i<=m;i++)
		{
			scanf("%d",&b[i]);
			s2=s2^b[i];
		}
		if(s1!=s2)
		{
			printf("No\n");
		}
		else if(m==1 || n-m>15)
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)
			{
				printf("1 ");
			}
			printf("\n");
		}
		else
		{
			x=0;
			for(int j=301;j<=n+300;j++)
			{
				h[j]=a[j];
			}
			dfs(301,300+n,1);
			if(x==0)
			{
				printf("No\n");
			}
		}
	}
	return 0;
}