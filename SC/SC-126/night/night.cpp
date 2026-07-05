#include <iostream>
#include <cstdio>
using namespace std;
int read()
{
	char c=getchar();
	int f=1,x=0;
	while(c<'0'||c>'9')
	{
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')
	{
		x=(x<<1)+(x<<3)+(c^'0');
		c=getchar();
	}
	return x*f;
}
void print(int x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x>9) print(x/10);
	putchar(x%10+'0');
}
const int N=255;
int T,n,m,ct,C,a[N],b[N],q[N],ans[N],L,R;
bool flag;
void dfs()
{
	if(R-L+1==m)
	{
		for(int i=L;i<=R;i++)
			if(q[i]!=b[i-L+1]) return;
		flag=true;
		return;
	}
	ans[++ct]=1;
	int x=q[L],y=q[L+1];
	q[++R]=(x^y);
	L+=2;
	dfs();
	if(flag) return;
	ct--;
	L-=2;
	q[L]=x,q[L+1]=y;
	R--;
	
	ans[++ct]=2;
	x=q[R],y=q[R-1];
	q[--L]=(x^y);
	R-=2;
	dfs();
	if(flag) return;
	ct--;
	R+=2;
	q[R]=x,q[R-1]=y;
	L++;
}
void solve1()
{
	L=101,R=100,ct=0;
	for(int i=1;i<=n;i++) q[++R]=a[i];
	flag=false;
	dfs();
	if(flag)
	{
		puts("Yes");
		for(int i=1;i<=ct;i++)
		{
			putchar(ans[i]+'0');
			putchar(' ');
		}
		putchar('\n');
	}
	else puts("No");
}
int main()
{
//	freopen("night2.in","r",stdin);
//	freopen("cdo.out","w",stdout);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C=read();
	T=read();
	while(T--)
	{
		n=read();
		m=read();
		int sum=0;
		for(int i=1;i<=n;i++)
		{
			a[i]=read();
			sum^=a[i];
		}
		for(int i=1;i<=m;i++) b[i]=read();
		if(m==1)
		{
			if(sum==b[1])
			{
				puts("Yes");
				for(int i=1;i<n;i++)
				{
					putchar('1');
					putchar(' ');
				}
				putchar('\n');
			}
			else puts("No");
			continue;
		}
		if(n<=16)
		{
			solve1();
			continue;
		}
		for(int i=1;i<=m;i++) sum^=b[i];
		if(!sum)
		{
			puts("Yes");
			for(int i=1;i<=n-m;i++)
			{
				putchar('1');
				putchar(' ');
			}
			putchar('\n');
		}
		else puts("No");
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

0 1
3 2
3 4 2
6 3

0 1
7 4
5 7 7 6 3 4 2
1 2 2 7
*/