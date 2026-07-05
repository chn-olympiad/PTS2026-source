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

const int N=210;
int n,k;
char c[N];
char t[N];
namespace case1
{
	bool check(int len)
	{
		int res=0;
		for(int l=1;l<=len;l++)
		{
			for(int r=l;r<=len;r++)
			{
				bool flag=false;
				for(int i=1;i<=n&&i+l-1<=r;i++)
				{
					if(c[i]<t[i+l-1])
					{
						flag=true;
						break;
					}
					if(c[i]>t[i+l-1])
					{
						flag=true;
						res++;
						break;
					}
				}
				if(!flag&&r-l+1<n)	res++;
			}
		}
		return res==k;
	}
	bool dfs(int x,int len)
	{
		if(x==len+1)
		{
			bool sg=false;
			for(int l=1;l+n-1<=len;l++)
			{
				bool flag=true;
				for(int i=1;i<=n;i++)
				{
					if(t[l+i-1]!=c[i])
					{
						flag=false;
						break;
					}
				}
				if(flag)
				{
					sg=true;
					break;
				}
			}
			if(!sg)	return false;
			if(check(len))
			{
				for(int i=1;i<=len;i++)	putchar(t[i]);
				puts("");
				return true;
			}
			return false;
		}
		t[x]='0';
		if(dfs(x+1,len))	return true;
		t[x]='1';
		if(dfs(x+1,len))	return true;
		return false;
	}
	void solve()
	{
		for(int len=n;len<=15;len++)
			if(dfs(1,len))	return;
		puts("Impossible");
	}
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	int cid=read(),T=read();
	while(T--)
	{
		n=read(),k=read();
		scanf("%s",c+1);
		if(cid<=3)	case1::solve();
		
	}
	return 0;
}