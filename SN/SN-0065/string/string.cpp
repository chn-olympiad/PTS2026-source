//SN-0065 乔景依 西安市铁一中学 
#include<bits/stdc++.h>
using namespace std;
int n,k;
int dp[2005],pre[2005][2];
string s;
void dfs(int x)
{
	if(x==0) return;
	cout<<1;
	for(int i=1;i<=pre[x][1];i++) cout<<0;
	dfs(pre[x][0]);
}
void solve()
{
	cin>>n>>k>>s;
	k-=n*(n+1)/2-1;
	if(k<0)
	{
		cout<<"Impossible"<<endl;
		return;
	}
	if(k==0)
	{
		cout<<s<<endl;
		return;
	}
	for(int i=0;i<=k;i++) dp[i]=0x3f3f3f3f;
	dp[0]=0;
	for(int i=1;i<n;i++)
	{
		int v=i+1;
		int w=i*(i+1)/2;
		for(int j=w;j<=k;j++)
		{
			if(dp[j]>dp[j-w]+v)
			{
				dp[j]=min(dp[j],dp[j-w]+v);
				pre[j][0]=j-w;
				pre[j][1]=v-1;
			}
		}
	}
//	for(int i=1;i<=20;i++) cout<<dp[i]<<' ';
	int ans=0x3f3f3f3f,id=0;
	for(int i=0;i<=k;i+=n-1)
	{
		int t=i/(n-1);
		if(dp[k-i]+t<ans)
		{
			id=i;
			ans=dp[k-i]+t;
		}
	}
	cout<<s;
	for(int i=1;i<=id/(n-1);i++) cout<<0;
	dfs(k-id);
	cout<<endl;
//	cout<<id<<' '<<ans<<endl;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--)
	{
		solve();
	}
	return 0;
}
