#include<bits/stdc++.h>
using namespace std;
int read()
{
	int s=0,f=1;
	char ch=getchar();
	while(!isdigit(ch))
	{
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)) s=s*10+ch-'0',ch=getchar();
	return s*f;
}
void write(int x)
{
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0');
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	read();
	int t=read();
	while(t--)
	{
		int n=read(),m=read();
		int a=0,b=0;
		for(int i=1;i<=n;i++)
			a^=read();
		for(int i=1;i<=m;i++)
			b^=read();
		if(a!=b) puts("No");
		else
		{
			puts("Yes");
			for(int i=1;i<=n-m;i++)
				putchar('1'),putchar(' ');
			putchar('\n');
		}
	}
	return 0;
}
