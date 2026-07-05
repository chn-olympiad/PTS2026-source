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
const int N=205;
string str;
int a[N],b[N];
int T,n,k,tid;
namespace SUB1
{
	void solve()
	{
		for(int len=1;len<=15;len++)
		{
			for(int i=0;i<(1<<len);i++)
			{
				for(int k=1;k<=len;k++)b[k]=((i>>(k-1))&1);
				int s=0,bz=0;
				for(int k=1;k<=len;k++)
				{
					for(int l=k;l<=len;l++)
					{
						if(b[l]<a[l-k+1]){s+=len-l+1;break;}
						if(l-k+1==n){bz=1;break;}
						if(b[l]>a[l-k+1])break;
						s++;
					}
				}
				if(s==k&&bz)
				{
					for(int k=1;k<=len;k++)printf("%d",b[k]);
					printf("\n");return ;
				}
			}
		}
		printf("Impossible\n");
	}
}
namespace SUB2
{
	bool f[4005][2005],g[4005][2005];
	int from[4005][2005];
	int coef[4005];
	void solve()
	{
		if(n==1){printf("Impossible\n");return ;}
		if(n==2)
		{
			for(int i=1;i<=k;i++)printf("0");printf("\n");
			return ;
		}
		memset(f,0,sizeof(f));
		memset(g,0,sizeof(g));
		f[0][0]=1;
		for(int i=1;i<=4000;i++)
		{
			coef[i]=0;
			for(int j=1;j<n;j++)coef[i]+=max(0,i-j+1);
		}
		for(int i=0;i<=2000;i++)
		{
			if(g[i][k])
			{
				int x=i,y=k;
				while(1)
				{
					int len=from[x][y];
					for(int i=1;i<=len;i++)printf("0");
					x=x-len-1,y=y-coef[len];
					if(!x&&!y)break;
					printf("1");
				}
				printf("\n");
				return ;
			}
			for(int j=0;j<=k;j++)
			{
				if(!f[i][j])continue;
				for(int l=1;j+coef[l]<=k&&i+l+1<=2000;l++)
				{
					f[i+l+1][j+coef[l]]=1;
					from[i+l+1][j+coef[l]]=l;
					if(l>=n)g[i+l+1][j+coef[l]]=1;
				}
			}
		}
		printf("Impossible\n");
	}
}
namespace SUB3
{
	bool f[4005][4005],g[4005][4005];
	int fromf[1005][4005],fromg[1005][4005],fromg1[1005][4005];
	int coef[4005];
	int calc(int i){return i*(i+1)/2;}
	void solve()
	{
		memset(f,0,sizeof(f));
		memset(g,0,sizeof(g));
		f[0][0]=1;
		for(int i=0;i<=1000;i++)
		{
			int now=calc(max(0,i-1));
			if(g[i][k+i])
			{
				int x=i,y=k+i,o=1;
				while(1)
				{
					
					int len;
					if(o==0)len=fromf[x][y];
					else len=fromg[x][y],o=fromg1[x][y];
					for(int i=1;i<=len;i++)printf("1");
					y-=x;
					x=x-len-1;
					if(len)y=y-(n*(n+1)/2-1+x*(n-1)+(n-1)*(len-n));
					if(!x&&!y)break;
					printf("0");
				}
//				exit(0);
				printf("\n");
				return ;
			}
			for(int j=0;j<=k;j++)
			{
				if(!f[i][j])continue;
				f[i+1][j+i+1]=1,fromf[i+1][j+i+1]=0;
				for(int l=n,s=n*(n+1)/2-1+i*(n-1);j+s<=k&&i+l+1<=1000;l++,s+=n-1)
				{
					f[i+l+1][j+s+i+l+1]=1;
					g[i+l+1][j+s+i+l+1]=1;
					fromf[i+l+1][j+s+i+l+1]=l;
					fromg[i+l+1][j+s+i+l+1]=l,fromg1[i+l+1][j+s+i+l+1]=0;
				}
			}
			for(int j=0;j<=k;j++)
			{
				if(!g[i][j])continue;
				g[i+1][j+i+1]=1,fromg[i+1][j+i+1]=0,fromg1[i+1][j+i+1]=1;
				for(int l=n,s=n*(n+1)/2-1+i*(n-1);j+s<=k&&i+l+1<=1000;l++,s+=n-1)
				{
					g[i+l+1][j+s+i+l+1]=1;
					fromg[i+l+1][j+s+i+l+1]=l;
					fromg1[i+l+1][j+s+i+l+1]=0;
				}
			}
		}
		printf("Impossible\n");
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&tid,&T);
	while(T--)
	{
		scanf("%d%d",&n,&k);
		cin>>str;
		int bz=1,bz1=1;
		for(int i=1;i<=n;i++)a[i]=str[i-1]-'0';
		for(int i=1;i<=n;i++)bz&=(a[i]==0),bz1&=(a[i]==1);
		if(bz)SUB2::solve();
		else if(n<=15)SUB1::solve();
		else SUB3::solve();
	}
}
