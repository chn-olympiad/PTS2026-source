#include <bits/stdc++.h>
using namespace std;
const int inf=0x3f3f3f3f;
int tid;
int n,m;
char s[205];
char ans[100020];
bool cmp(char *s,int x,int lenx,char *t,int y,int leny)
{
	for(int i=1;i<=min(lenx,leny);i++)
	{
		if(s[x+i-1]<t[y+i-1]) return true;
		if(s[x+i-1]>t[y+i-1]) return false;
	}
	return lenx<leny;
}
bool check(int len)
{
	bool fl=false;
	for(int l=1,r=n;r<=len;l++,r++)
	{
		bool f=true;
		for(int j=l;j<=r;j++) if(ans[j]!=s[j-l+1]) f=false;
		if(f) fl=true;
	}
	if(!fl) return false;
	int ret=0;
	for(int l=1;l<=len;l++) for(int r=l;r<=len;r++) ret+=cmp(ans,l,r-l+1,s,1,n);
	return ret==m;
}
namespace Sub1
{
	void solve()
	{
		for(int i=n;i<=15;i++)
		{
			for(int s=0;s<(1<<i);s++)
			{
				for(int j=0;j<i;j++) ans[j+1]=(s>>j&1)+'0';
				if(check(i))
				{
					for(int j=1;j<=i;j++) printf("%c",ans[j]);
					printf("\n");
					return;
				}
			}
		}
		printf("Impossible\n");
	}
}
namespace Sub2
{
	int tot;
	int val[100020];
	int num[100020];
	int dp[3020][2];
	int pre[3020][2];
	inline int calc(int l,int r){return (l+r)*(r-l+1)/2;}
	void solve()
	{
		if(n==1)
		{
			printf("Impossible\n");
			return;
		}
		tot=0;
		while(1)
		{
			tot++;
			val[tot]=calc(max(0,tot-n+2),tot);
			num[val[tot]]=tot;
			if(val[tot]>m) break;
		}
		tot--;
		memset(dp,0x3f,sizeof(dp));
		dp[0][0]=0;
		for(int i=1;i<=tot;i++)
		{
			for(int j=val[i];j<=m;j++)
			{
				for(int o:{0,1})
				{
					if(dp[j][i>=n?1:o]>dp[j-val[i]][o]+i+1)
					{
						dp[j][i>=n?1:o]=dp[j-val[i]][o]+i+1,pre[j][i>=n?1:o]=(j-val[i])<<1|o;
					}
				}
			}
		}
		if(dp[m][1]==inf)
		{
			printf("Impossible\n");
			return;
		}
		int x=m,o=1;
		while(x)
		{
			int res=pre[x][o];
			if(x!=m) printf("1");
			for(int i=1;i<=num[x-(res>>1)];i++) printf("0");
			x=res>>1;o=res&1;
		}
		printf("\n");
	}
}
void solve()
{
	cin>>n>>m;
	scanf("%s",s+1);
	if(1<=tid && tid<=3)
	{
		Sub1::solve();
		return;
	}
	if(4<=tid && tid<=6)
	{
		Sub2::solve();
		return;
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t;
	cin>>tid>>t;
	while(t--) solve();
}
