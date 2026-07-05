#include<bits/stdc++.h>
using namespace std;
const int maxn=250;
int op[maxn+10],c,cnt,t,m,n,p;
bool bz[maxn+10],bza;
long long a[maxn+10],b[maxn+10];
long long suma,sumb,sumn;
long long rd()
{
	bool bz=false;
	char ch=getchar();
	long long ans=0;
	while(!isdigit(ch))
	{
		if(ch=='-')
			bz=true;
		ch=getchar();
	}
	while(isdigit(ch))
	{
		ans=(ans<<3)+(ans<<1)+ch-'0';
		ch=getchar();
	}
	if(bz)
		return -ans;
	return ans;
}
void wrt(long long x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x<=9)
		putchar(x+'0');
	else
	{
		wrt(x/10);
		putchar(x%10+'0');
	}
	return;
}
void dfs(int x)
{
	int i,u,v;
	if(bza)
		return;
	if(x==n-m+1)
	{
		for(i=1;i<=m;++i)
			if(a[i]!=b[i])
				break;
		if(i==m+1)
		{
			bza=true;
			puts("Yes");
			for(i=1;i<=n-m;++i)
				printf("%d ",op[i]);
			printf("\n");
		}
		return;
	}
	op[x]=1;
	a[n-x+2]=a[1]^a[2];
	u=a[1];
	v=a[2];
	for(i=1;i<=n-x;++i)
		a[i]=a[i+2];
	dfs(x+1);
	for(i=n-x+1;i>=3;--i)
		a[i]=a[i-2];
	a[1]=u;
	a[2]=v;
	if(bza)
		return;
	op[x]=2;
	a[0]=a[n-x]^a[n-x+1];
	u=a[n-x];
	v=a[n-x+1];
	for(i=n-x;i>=1;--i)
		a[i]=a[i-1];
	dfs(x+1);
	for(i=1;i<=n-x-1;++i)
		a[i]=a[i+1];
	a[n-x]=u;
	a[n-x+1]=v;
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int i,j,k;
	c=rd();
	t=rd();
	while(t--)
	{
		n=rd();
		m=rd();
		for(i=1;i<=n;++i)
			a[i]=rd();
		for(i=1;i<=m;++i)
			b[i]=rd();
		suma=sumb=0;
		for(i=1;i<=n;++i)
			suma^=a[i];
		for(i=1;i<=m;++i)
			sumb^=b[i];
		if(suma!=sumb)
		{
			puts("No");
			continue;
		}
		if(m==1)
		{
			puts("Yes");
			for(i=1;i<=n-1;++i)
				printf("1 ");
			printf("\n");
			continue;
		}
		if(n==m)
		{
			for(i=1;i<=n;++i)
			{
				if(a[i]!=b[i])
				{
					puts("No");
					break;
				}
			}
			if(i==n+1)
				puts("Yes\n");
			continue;
		}
		/*for(i=1;i<=n;++i)
		{
			p=(i+n-2)%n+1;
			cnt=0;
			for(i=1;i<=n;++i)
				bz[i]=false;
			for(j=1;j<=m;++j)
			{
				summ=0;
				while(1)
				{
					if(p==n)
					{
						p=1;
						++cnt;
						if(cnt>=2)
							break;
					}
					else ++p;
					summ^=a[p];
					if(summ==b[j])
						break;
				}
				if(cnt>=2)
					break;
				bz[p]=true;
			}
		}*/
		bza=0;
		dfs(1);
		if(!bza)
			puts("No");
	}
	return 0;
}
