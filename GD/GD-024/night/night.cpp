#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define vii vector<int>
#define vll vector<ll>
#define pb push_back
#define ppb pop_back
#define mp make_pair
#define fi first
#define sec second
#define pii pair<int,int>
#define vpi vector<pii>
#define qii queue<int>
using namespace std;
const int N=1005;
int tid,T;
int n,m;
int a[N],b[N],c[N];
namespace SUB1
{
	void solve()
	{
		for(int i=0;i<(1<<(n-m));i++)
		{
			int l=1,r=n;
			for(int i=1;i<=n;i++)c[i]=a[i];
			for(int j=0;j<n-m;j++)
			{
				if((i>>j)&1)c[++r]=(c[l]^c[l+1]),l+=2;
				else c[--l]=(c[r]^c[r-1]),r-=2;
			}
			int bz=0;
			for(int j=l;j<=r;j++)if(c[j]!=b[j-l+1])bz=1;
			if(bz)continue;
			printf("Yes\n");
			for(int j=0;j<n-m;j++)if((i>>j)&1)printf("1 ");else printf("2 ");
			printf("\n");
			return ;
		}
		printf("No\n");
	}
}
int CNT=0;
namespace SUB2
{
	int s[N];
	int f[N][N],las[N][N];
	void solve()
	{
		if((n-m)%3!=0){printf("No\n");return ;}
		int l=1;
		while(a[l]==b[l]&&l<=m)l++;
		for(int i=1;i<=n;i++)s[i]=(s[i-1]^a[i]);
		if(l==m+1)
		{
			if((s[l-1]^s[n])==0&&(n-l+1)%3==0)
			{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)printf("1 ");
				printf("\n");
			}
			else printf("No\n");
			return ;
		}
		for(int i=0;i<=n;i++)for(int j=0;j<=m;j++)f[i][j]=0;
		f[l-1][l-1]=1;
		for(int i=1;i<=n;i++)
		{
			for(int j=0;j<m;j++)
			{
				if(f[i][j])
				{
					for(int k=i+4;k<=n;k+=3)
					{
						if((s[k]^s[i])==b[j+1])f[k][j+1]=1,las[k][j+1]=i;
					}
				}
			}
		}
		if(f[n][m])
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)printf("1 ");
			printf("\n");
		}
		else printf("No\n");
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&tid,&T);
	while(T--)
	{
		scanf("%d%d",&n,&m);
		int s1=0,s2=0;
		for(int i=1;i<=n;i++)scanf("%d",&a[i]),s1^=a[i];
		for(int i=1;i<=m;i++)scanf("%d",&b[i]),s2^=b[i];
		int bz1=1;
		if(n<3||m<3)bz1=0;
		if(a[1]!=1||a[2]!=1||a[3]!=1||b[1]!=1||b[2]!=1||b[3]!=1)bz1=0;
		for(int i=4;i<=n;i++)if(a[i]&1)bz1=0;
		for(int i=4;i<=m;i++)if(b[i]&1)bz1=0;
		if(s1!=s2){printf("No\n");continue;}
		if(m==1)
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)printf("1 ");
			printf("\n");
			continue;
		}
		if(n-m<=16)SUB1::solve();
		else if(bz1)SUB2::solve();
	}
}
