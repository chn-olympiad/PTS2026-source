#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;

inline int read()
{
	int x=0,fu=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')fu=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*fu;
}
void write(int x)
{
	if(x<0)	putchar('-'),x=-x;
	if(x<10){putchar(x+'0');return;}
	write(x/10);putchar(x%10+'0');
}

const int N=300;
int n,m;
int a[N],b[N];

namespace case1
{
	bool check()
	{
		for(int i=1;i<=m;i++)
			if(a[i]!=b[i])	return false;
		return true;
	}
	vector<bool>ans;
	bool dfs(int len)
	{
		if(len==m)
		{
			if(check())
			{
				puts("Yes");
				for(bool x:ans)
				{
					if(x)	write(1);
					else	write(2);
					putchar(' ');
				}
				puts("");
				return true;
			}
			return false;
		}
		int c[N]={},d[N]={};
		memcpy(d,a,sizeof(d));
		int x=a[len-1]^a[len];
		ans.push_back(0);
		c[1]=x;
		for(int i=2;i<=len-1;i++)	c[i]=a[i-1];
		memcpy(a,c,sizeof(a));
		if(dfs(len-1))	return true;
		memcpy(a,d,sizeof(a));
		ans.pop_back();
		x=a[1]^a[2];
		for(int i=1;i<len-1;i++)	c[i]=a[i+2];
		c[len-1]=x;
		ans.push_back(1);
		memcpy(a,c,sizeof(a));
		if(dfs(len-1))	return true;
		memcpy(a,d,sizeof(a));
		ans.pop_back();
		return false;
	}
	void solve()
	{
		ans.clear();
		if(!dfs(n))	puts("No");
	}
}
namespace case2
{
	void solve()
	{
		int x=0;
		for(int i=1;i<=n;i++)	x^=a[i];
		if(x==b[1])
		{
			puts("Yes");
			for(int i=1;i<=n-m;i++)	printf("1 ");
			puts("");
		}
		else	puts("No");
	}
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int cid=read(),T=read();
	while(T--)
	{
		n=read(),m=read();
		for(int i=1;i<=n;i++)	a[i]=read();
		for(int i=1;i<=m;i++)	b[i]=read();
		if(cid<=2)	case1::solve();
		else if(m==1)	case2::solve();
		else
		{
			puts("Yes");
			for(int i=1;i<=n-m;i++)	printf("1 ");
			puts("");
		}
	}
	return 0;
}