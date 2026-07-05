#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,k,minlen;
string s,mins;
inline void dfs(int dep,string ss)
{
	if(dep!=1)
	{
		int len=ss.size(),pd=1,kk=0;
		for(int i=0;i<len;i++)
		{
			for(int j=i;j<len;j++)
			{
				string now="";
				for(int k=i;k<=j;k++)
					now+=ss[k];
				if(now==s)
					pd=0;
				if(now<s)
					kk++;
			}
		}
		if(kk==k&&pd==0)
		{
			if(len<minlen)
				minlen=len,mins=ss;
		}
	}
	if(dep>15||dep>minlen+1)
		return;
	dfs(dep+1,ss+'0'),dfs(dep+1,ss+'1');
}
int a[101],dp[2001];
string ss[2001],yb[101];
signed main()
{
	ios::sync_with_stdio(false);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	for(int i=1;i<=70;i++)
	{
		a[i]=i*(i+1)/2,yb[i]="1";
		for(int j=1;j<=i;j++)
			yb[i]+='0';
	}
	dp[0]=0,ss[0]="";
	for(int i=1;i<=2000;i++)
	{
		dp[i]=1e9+1;
		for(int j=1;j<=70&&a[j]<=i;j++)
		{
			if(dp[i-a[j]]+j+1<dp[i])
				dp[i]=dp[i-a[j]]+j+1,ss[i]=ss[i-a[j]]+yb[j];
		}
	}
	int id,t;
	cin>>id>>t;
	while(t--)
	{
		cin>>n>>k;
		cin>>s;
		if(id==4||id==5||id==6)
		{
			if(n==1&&k==0)
			{
				cout<<"0\n";
				continue;
			}
			if(n==1&&k!=0)
			{
				cout<<"Impossible\n";
				continue;
			}
			int sy=k-n*(n+1)/2+1;
			if(sy<0)
			{
				cout<<"Impossible\n";
				continue;
			}
			int li=sy/(n-1),minlen=1e9+1,mini;
			for(int i=0;i<=li;i++)
			{
				int now=sy-(n-1)*i;
				if(now>n*(n-1)/2)
					continue;
				if(i+n+dp[now]<minlen)
					minlen=i+n+dp[now],mini=i;
			}
			cout<<s;
			for(int i=1;i<=mini;i++)
				cout<<'0';
			cout<<ss[sy-(n-1)*mini]<<"\n";
			continue;
		}
		minlen=1e9+1,dfs(1,"");
		if(minlen>10000000)
			cout<<"Impossible\n";
		else
			cout<<mins<<"\n";
	}
	return 0;
}
