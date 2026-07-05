#include<bits/stdc++.h>
using namespace std;
const int N=300;
int c,t,n,m,a[N],b[N],f=0,sx[N],num_sx=0;
int check()
{
	for(int i=1;i<=m;i++)
	{
		if(a[i]!=b[i]) return 0;
	}
	return 1;
}
void dfs2();
void dfs1()
{
	if(n==m)
	{
		if(check()) f=1;
		return;
	}
	int c[N]={};
	for(int i=1;i<=n;i++)
		c[i]=a[i];
	for(int i=1;i<=n-2;i++)
		a[i]=c[i+2];
	a[n-1]=c[1] xor c[2];
	n-=1;
	dfs1();
	if(f==1) {sx[++num_sx]=1;return;}
	dfs2();
	if(f==1) {sx[++num_sx]=1;return;}
	n=n+1;
	for(int i=1;i<=n;i++) a[i]=c[i];
}
void dfs2()
{
	if(n==m)
	{
		if(check()) f=1;
		return;
	}
	int c[N]={};
	for(int i=1;i<=n;i++)
		c[i]=a[i];
	for(int i=2;i<=n-1;i++)
		a[i]=c[i-1];
	a[1]=c[n-1] xor c[n];
	n-=1;
	dfs1();
	if(f==1) {sx[++num_sx]=2;return;}
	dfs2();
	if(f==1) {sx[++num_sx]=2;return;}
	n=n+1;
	for(int i=1;i<=n;i++) a[i]=c[i];
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)
	{
		f=0;
		memset(sx,0,sizeof(sx));
		num_sx=0;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)
			scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)
			scanf("%d",&b[i]);
		if(n==m) {printf("Yes\n\n");continue;}
		dfs1();
		dfs2();
		if(f)
		{
			printf("Yes\n");
			for(int i=num_sx;i>=1;i--)
			{
				printf("%d ",sx[i]);
			}
			printf("\n");
		}
		else printf("No\n");
	}
	return 0;
}