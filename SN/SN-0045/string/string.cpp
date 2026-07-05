#include<cstdio>
#include<iostream>
#include<string>
#include<algorithm>
using namespace std;
int c,T,n,k,f[50][2005],b[20],val,flg;
string s;
void check(int mx)
{
	int fl=0,cnt=0;
	for(int i=1;i<=mx;i++)
	{
		for(int j=0,k=i;j<n&&k<=mx;j++,k++)
		{
			if(s[j]-'0'>b[k])
			{
				cnt+=mx-k+1;
				break;
			}
			if(s[j]-'0'<b[k]) break;
			cnt+=(j!=n-1),fl|=(j==n-1);
		}
	}
	if(fl&&cnt==k)
	{
		for(int i=1;i<=mx;i++)
		{
			printf("%d",b[i]);
		}
		printf("\n");
		flg=1;
	}
}
void dfs(int x,int mx)
{
	if(x==mx+1)
	{
		check(mx);
		return;
	}
	b[x]=1;
	dfs(x+1,mx);
	if(flg) return;
	b[x]=0;
	dfs(x+1,mx);
}
void solve(int x,int y)
{
	if(x==0&&y==0) return;
	if(f[x][y]==f[x-1][y]) solve(x-1,y);
	else
	{
		printf("1");
		for(int i=1;i<=x;i++) printf("0");
		solve(x,y-x*(x+1)/2);
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	for(int i=1;i<=2000;i++) f[0][i]=1e9;
	for(int i=1;i<=45;i++)
	{
		int x=i*(i+1)/2;
		for(int j=1;j<x;j++) f[i][j]=f[i-1][j];
		for(int j=x;j<=2000;j++)
		{
			f[i][j]=min(f[i-1][j],f[i][j-x]+i+1);
		}
	}
	while(T--)
	{
		scanf("%d%d",&n,&k);
		cin>>s;
		if(c>=4&&c<=6)
		{
			int x=(n+1)*n/2-1;
			if(k<x||(n==1&&k!=0))
			{
				printf("Impossible\n");
				continue;
			}
			int mn=1e9,id=0;
			for(int i=x,j=0;i<=k;i+=n-1,j++)
			{
				int t=n+j+f[n-1][k-i];
				if(t<mn) mn=t,id=j;
			}
			if(mn>=1e9)
			{
				printf("Impossible\n");
				continue;
			}
			for(int i=1;i<=n+id;i++) printf("0");
			solve(n-1,k-x-id*(n-1));
			printf("\n");
			continue;
		}
		flg=0;
		for(int i=n;i<=15;i++)
		{
			if(!flg) dfs(1,i);
		}
		if(!flg) printf("Impossible\n");
	}
	return 0;
}
