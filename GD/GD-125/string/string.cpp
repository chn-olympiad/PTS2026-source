#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e2+10;
inline int read()
{
	int x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9')
	{
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x*f;
}
int n,K,m;
char s[N],a[N];
bool CHK;
void dfs(int t)
{
	if(CHK)return;
	if(t>m)
	{
		bool flag=1;
		string S="";
		for(int i=1;i<=n;i++)S=S+s[i];
		for(int i=1;i+n-1<=m;i++)
		{
			string T="";
			for(int j=i;j<=i+n-1;j++)T=T+a[j];
			if(S==T)
			{
				flag=0;
				break;
			}
		}
		if(flag)return;
		int cnt=0;
		for(int l=1;l<=m;l++)
		{
			for(int r=l;r<=m;r++)
			{
				string T="";
				for(int i=l;i<=r;i++)T=T+a[i];
				if(S>T)++cnt;
			}
		}
		if(cnt==K)
		{
			CHK=1;
			for(int i=1;i<=m;i++)putchar(a[i]);
			puts("");
			return;
		}
		return;
	}
	a[t]='0';dfs(t+1);
	a[t]='1';dfs(t+1);
}
bool chk(int len)
{
	CHK=0;
	m=len;
	dfs(1);
	return CHK;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read();
	int T=read();
	while(T--)
	{
		n=read(),K=read();
		scanf("%s",s+1);
		bool flag=1;
		for(int i=n;i<=15;i++)
		{
			if(chk(i))
			{
				flag=0;
				break;
			}
		}
		if(flag)puts("Impossible");
	}
	return 0;
}
/*
*/
