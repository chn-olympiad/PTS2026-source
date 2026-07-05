#include <bits/stdc++.h>
using namespace std;
const int MAXN=210,MAXK=3010;
int n,k,s[MAXN];
char tmp[MAXN];
void solvea(int mx)
{
	for(int len=n;len<=mx;len++)
		for(int i=0;i<(1<<len);i++)
		{
			bool fla=0;
			for(int j=0;j+n<=len;j++)
			{
				bool fla1=0;
				for(int u=0;u<n;u++)
					if(s[u]!=((i>>(j+u))&1))
						{ fla1=1; break;}
				if(!fla1) { fla=1; break;}
			}
			if(!fla) continue;
			int res=0;
			for(int j=0;j<len;j++)
			{
				int u=0; bool o=0;
				while(j+u<len)
				{
					int x=((i>>(j+u))&1);
					if(u<n&&x>s[u]&&o==0) break;
					if(o==0&&u==n-1&&x==s[u]) break;
					if(u<n-1&&x<s[u]) o=1;
					res++; u++;
				}
			}
			if(res==k)
			{
				for(int j=0;j<len;j++) printf("%d",((i>>j)&1));
				printf("\n"); return;
			}
		}
	printf("Impossible\n");
}
int val[MAXK],dp[MAXK],pre[MAXK];
void solveb()
{
	if(n==1) { printf("Impossible\n"); return;}
	for(int i=1;i<=n;i++)
		val[i]=(i*(i-1))/2;
	int mx=0;
	for(int i=n+1;i;i++)
	{
		val[i]=((i*2-n)*(n-1))/2;
		if(val[i]>k) { mx=i-1; break;}
	}
	for(int i=1;i<=mx;i++)
		if(val[i]>k) { mx=i; break;}
	if(mx<=n) { printf("Impossible\n"); return;}
	for(int j=0;j<=k;j++)
		{ dp[j]=j*2; pre[j]=2;}
	for(int i=3;i<=mx;i++)
		for(int j=val[i];j<=k;j++)
			if(dp[j-val[i]]+i<=dp[j])
			{
				dp[j]=dp[j-val[i]]+i;
				pre[j]=i;
			}
	int kk=k;
	while(kk)
	{
		for(int i=1;i<pre[kk];i++) printf("0");
		kk-=val[pre[kk]];
		if(kk) printf("1");
	}
	printf("\n");
}
void solvec()
{
	if((n+2)*(n-1)>k*2) { printf("Impossible\n"); return;}
	solvea(200);
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int id,T; scanf("%d%d",&id,&T);
	while(T--)
	{
		scanf("%d%d",&n,&k); cin>>tmp;
		for(int i=0;i<n;i++) s[i]=tmp[i]-'0';
		if(id<=3) solvea(15);
		else if(id<=6) solveb();
		else if(id<=9) solvec();
	}
	return 0;
}
