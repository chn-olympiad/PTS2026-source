#include<bits/stdc++.h>
using namespace std;
const int maxn=200;
int c,t,m,n,p=maxn;
bool a[maxn+10],b[maxn+10],ca[maxn+10];
char s[maxn+10];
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
void dfsa(int x)
{
	int cnt=0,i,j,op=0;
	for(i=1;i<=x-1;++i)
	{
		op=0;
		for(j=1;j<=x-i;++j)
		{
			if(!op&&j>=n+1)
				op=2;
			else if(!op&&b[i+j-1]!=a[j])
			{
				if(b[i+j-1]<a[j])
					op=1;
				else op=2;
			}
			if(op==1)
				++cnt;
		}
	}
	if(cnt>=m+1)
		return;
	else if(cnt==m)
	{
		if(x-1<p)
		{
			p=x-1;
			for(i=1;i<=p;++i)
				ca[i]=b[i];
		}
		return;
	}
	if(x==16)
		return;
	b[x]=0;
	dfsa(x+1);
	b[x]=1;
	dfsa(x+1);
	return;
}
void dfsb(int x)
{
	int i;
	for(i=1;i<=n;++i)
		b[x+i-1]=a[i];
	dfsa(x+n);
	if(x==15-n+1)
		return;
	b[x]=0;
	dfsb(x+1);
	b[x]=1;
	dfsb(x+1);
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int i;
	c=rd();
	t=rd();
	while(t--)
	{
		n=rd();
		m=rd();
		scanf("%s",s);
		for(i=1;i<=n;++i)
			a[i]=s[i-1]-'0';
		p=maxn;
		dfsb(1);
		if(p==maxn)
			puts("Impossible");
		else
		{
			for(i=1;i<=p;++i)
				wrt(ca[i]);
			putchar('\n');
		}
	}
	return 0;
}
