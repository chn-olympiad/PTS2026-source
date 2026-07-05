#include <bits/stdc++.h>
using namespace std;
string s;
int n,k,flag=0;
void dfs(string t)
{
	if(t.size()>15||flag) return;
	int cnt=0,nflag=0;
	for(int i=0;i<t.size();i++)
	for(int j=i;j<t.size();j++)
	{
		if(t.substr(i,j-i+1)<s) cnt++;
		if(t.substr(i,j-i+1)==s) nflag=1;
	}
	if(cnt==k&&nflag)
	{
		cout<<t<<'\n';
		flag=1;
		return;
	}
	dfs(t+'0');dfs(t+'1');
}
void solve1()
{
	flag=0;
	cin>>n>>k;
	cin>>s;
	dfs("");
	if(!flag) cout<<"Impossible\n";
}
int dp[2010];
pair<int,int> fm[2010];
void solve2()
{
	memset(dp,0x3f,sizeof dp);
	cin>>n>>k>>s;
	if(k<n*(n+1)/2-1)
	{
		cout<<"Impossible\n";
		return;
	}
	dp[0]=0;
	for(int i=1;i<=2000;i++)
	{
		int add;
		if(i<n)
		add=i*(i+1)/2;
		else
		add=(n-1)*(2*i-n+2)/2;
		if(add>2000) break;
		for(int j=2000;j>=add;j--)
		{
			if(dp[j]>dp[j-add]+i+1)
			{
				dp[j]=dp[j-add]+i+1;
				fm[j]={j-add,i};
			}
		}
	}
	if(dp[k]>1e8)
	{
		cout<<"Impossible\n";
		return;
	}
	int now=k,nflag=0;
	while(now)
	{
		if(nflag)
		cout<<1;
		nflag=1;
		for(int i=1;i<=fm[now].second;i++) cout<<0;
		now=fm[now].first;
	}
	cout<<'\n';
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int id,t;
	cin>>id>>t;
	while(t--)
	{
		if(id<=3) solve1();
		else solve2();
	}
}
