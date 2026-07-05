#include<cstdio>
#include<iostream>
using namespace std;
const int maxn=205;
int c,t,n,k,s[maxn];
int g[maxn],ans;
int len,flag,ff;
inline bool calc(int l,int r)
{
	int tmp=min(n,r-l+1);
	for(int i=1;i<=tmp;i++)
		if(s[i]^g[l+i-1])return g[l+i-1]<s[i];
	if(r-l+1==n)ff=1;
	return r-l+1<n;
}
inline bool check()
{
	ans=0;ff=0;
	for(int i=1;i<=len;i++)
		for(int j=i;j<=len;j++)
			if(calc(i,j))
				ans++;
	if(ans==k&&ff)
	{
		for(int i=1;i<=len;i++)
			printf("%d",g[i]);
		printf("\n");
	}
	return ans==k&&ff;
}
inline bool dfs(int x)
{
	if(!x)return check();
	g[x]=0;
	if(dfs(x-1))return true;
	g[x]=1;
	return dfs(x-1);
}
void solve()
{
	flag=0;
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;i++)
		scanf("%1d",&s[i]);
	if(1<=c&&c<=3)
	{
		for(int i=1;i<=15;i++)
		{
			len=i;
			if(dfs(i))return;
		}
		printf("Impossible\n");
	}
	else if((4<=c&&c<=6)||!c)
	{
		int tmp=n-1;
		k-=(n*(n-1)/2+n-1);
		if(k<0)
		{
			printf("Impossible\n");
			return;
		}
		for(int i=1;i<=n;i++)
			printf("%d",s[i]);
		while(k>=tmp)
		{
			printf("0");
			k-=tmp;
		}
		if(!k)
		{
			printf("\n");
			return;
		}
		while(k>0)
		{
			printf("1");
			int i=0;
			for(;(i+1)*i/2+i+1<=k;i++)
			{
				printf("0");
			}
			k-=((i-1)*i/2+i);
		}
		printf("\n");
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)solve();
	return 0;
}
/*
4 1
3 9
000
*/
