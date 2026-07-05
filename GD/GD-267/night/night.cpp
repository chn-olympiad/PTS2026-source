#include<bits/stdc++.h>
using namespace std;
long long cc,t,n,m,a[255],b[255],hd,tl,c[505],ans[255];
void read(long long &x)
{
	x=0;
	int w=1;
	char ch=0;
	while('0'>ch||'9'<ch)
	{
		if(ch=='-') w=-1;
		ch=getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	x*=w;
}
bool dfs(long long o)
{
	if(o>n-m)
	{
		for(int i=hd;i<=tl;i++) if(c[i]!=b[i-hd+1]) return 0;
		return 1;
	}
	long long aa=c[hd],bb=c[hd+1];
	c[++tl]=c[hd]^c[hd+1];
	hd+=2;ans[o]=1;
	if(dfs(o+1)) return 1;
	tl--;
	hd-=2;
	c[hd]=aa;c[hd+1]=bb;
	
	aa=c[tl],bb=c[tl-1];
	c[--hd]=c[tl]^c[tl-1];
	tl-=2;ans[o]=2;
	if(dfs(o+1)) return 1;
	tl+=2;
	hd++;
	c[tl]=aa;c[tl-1]=bb;
	return 0;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(cc);read(t);
	while(t--)
	{
		read(n);read(m);
		for(int i=1;i<=n;i++) read(a[i]);
		for(int i=1;i<=m;i++) read(b[i]);
		long long cc=0;
		for(int i=1;i<=n;i++) cc^=a[i];
		for(int i=1;i<=m;i++) cc^=b[i];
		if(cc){printf("No\n");continue;}
		if(n<=16&&m<=16)
		{
			hd=1;tl=n;
			for(int i=1;i<=n;i++) c[i]=a[i];
			if(dfs(1))
			{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("%lld ",ans[i]);
				putchar('\n');
			}
			else printf("No\n");
		}
		else
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("%lld ",1ll);
			putchar('\n');
		}
	}
	
	return 0;
}
