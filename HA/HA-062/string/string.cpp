#include<bits/stdc++.h>
#define pir pair<int,int>
#define mp make_pair
#define fi first
#define se second
#define pb push_back
using namespace std;
inline int re()
{
	char c=getchar();
	int x=0,f=1;
	while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*f;
}
int st;
int C,T;
const int N=3010,INF=0x3f3f3f3f;
int n,k;
namespace case1
{
	char s[N];
	char t[N];
	char res[N];
	int minn=0x3f3f3f3f;
	void dfs(int c)
	{
		if(c>=15) return;
		if(c>=n)
		{
			bool flag=0;
			int cnt=0;
			for(int i=1;i<=c;i++)
			{
				int pos=0;
				for(int j=i;j<=c;j++)
				{
					pos++;
					if(t[j]<s[pos])
					{
						cnt+=c-j+1;
						break;
					}
					else if(t[j]>s[pos]) break;
					else if(pos<n) cnt++;
					if(pos==n) flag=1;
				}
			}
			if(cnt==k&&flag&&minn>c)
			{
				minn=c;
				for(int i=1;i<=c;i++) res[i]=t[i];
			}
		}
		t[c+1]='0';
		dfs(c+1);
		t[c+1]='1';
		dfs(c+1);
		t[c+1]=0;
		return;
	}
	void solve()
	{
		scanf("%s",s+1);
		dfs(0);
		if(minn==0x3f3f3f3f) printf("Impossible\n");
		else printf("%s\n",res+1);
		return;
	}
	void clear()
	{
		for(int i=0;i<=20;i++) s[i]=t[i]=res[i]=0;
		minn=0x3f3f3f3f;
	}
}
namespace case2
{
	char s[N];
	int res[N];
	int dp[N][N];
	int from[N][N];
	void solve()
	{
		scanf("%s",s+1);
		int lim=0;
		for(int i=1;;i++)
		{
			for(int j=1;j<=min(i,n-1);j++) res[i]+=i-j+1;
			if(res[i]>k||res[i]==res[i-1])
			{
				lim=i-1;
				break;
			}
		}
		if(lim<n)
		{
			printf("Impossible\n");
			return;
		}
		for(int i=0;i<=lim;i++) for(int j=0;j<=k;j++) dp[i][j]=INF;
		dp[0][res[n]]=n;
		for(int i=1;i<=lim;i++)
		{
			for(int j=0;j<=k;j++)
			{
				for(int l=0;j-l*res[i]>=0;l++)
				{
					if(dp[i][j]>dp[i-1][j-l*res[i]]+j*(i+1))
					{
						dp[i][j]=dp[i-1][j-l*res[i]]+j*(i+1);
						from[i][j]=l;
					}
				}
			}
		}
		int minpos=-1;
		for(int i=0;i<=lim;i++)
			if(minpos==-1||dp[minpos][k]>dp[i][k]) minpos=i;
		if(dp[minpos][k]==INF) printf("Impossible\n");
		else
		{
			int now=minpos,fk=k;
			while(now)
			{
				for(int i=1;i<=from[now][fk];i++) printf("0");
				fk-=(now+1)*from[now][fk];
				now--;
				printf("1");
			}
			for(int i=1;i<=n;i++) printf("0");
			printf("\n");
		}
		return;
	}
	void clear()
	{
		for(int i=0;i<=3000;i++)
		{
			res[i]=0;
			for(int j=0;j<=3000;j++) from[i][j]=dp[i][j]=0;
		}
		return;
	}
}
int ed;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	C=re();T=re();
	while(T--)
	{
		n=re();k=re();
		if(C<=3)
		{
			case1::solve();
			case1::clear();
		}
		else
		{
			case2::solve();
			case2::clear();
		}
	}
	return 0;
}

