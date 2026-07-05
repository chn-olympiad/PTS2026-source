#include<bits/stdc++.h>
using namespace std;
string a;
long long n,m;
long long k[2020];
long long dp[2020];
long long f[2020];
long long d[2020];
long long dfs (long long w)
{
	if (w>15) return false;
	long long i,j;
	bool flag;
	for (i=1;i<=w-n+1;i++)
	{
		flag=true;
		for (j=1;j<=n;j++)
		{
			if (d[i+j-1]!=a[j-1]-'0')
			{
				flag=false;
				break;
			}
		}
		if (flag) break;
	}
	if (flag)
	{
		
		long long cnt=0;
		for (i=1;i<=w;i++)
		{
			bool f=false;
			for (j=i;j<=w;j++)
			{
				if (j-i+1>n)
				{
					if (f) cnt++;
					else break;
				}
				else
				{
					if (d[j]>a[j-i])
					{
						break;
					}
					if (d[j]<a[j-i])
					{
						f=true;
						cnt++;
					}
					if (d[j]==a[j-i])
					{
						cnt+=f;
					}
				}
			}
		}
		if (cnt==m)
		{
			return w;
		}
	}
	w++;
	d[w]=0;
	long long op=dfs(w);
	if (op) return op;
	d[w]=1;
	op=dfs(w);
	if (op) return op;
	return 0;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	long long T;
	cin>>T>>T;
	while (T--)
	{
		long long i,j;
		cin>>n>>m;
		cin>>a;
		bool flag=true;
		for (i=0;i<n;i++)
		{
			if (a[i]!='0') flag=false;
		}
		if (flag)
		{
			if (n==1||(n-1)*(n+2)/2>m)
			{
				cout<<"Impossible"<<endl;
				continue;
			}
			long long ans=0;
			for (i=1;i<n;i++)
			{
				k[i]=k[i-1]+i;
			}
			for (i=n;i<=1000;i++)
			{
				k[i]=k[i-1]+n-1;
			}
			dp[0]=0;
			for (i=1;i<=m;i++)
			{
				dp[i]=1e18;
				f[i]=0;
			}
			for (i=1;i<=1000;i++)
			{
				for (j=k[i];j<=m;j++)
				{
					if (dp[j]>dp[j-k[i]]+i)
					{
						dp[j]=dp[j-k[i]]+i;
						f[j]=i;
					}
				}
			}
			while (m>0)
			{
				for (i=1;i<=f[m];i++)
				{
					cout<<0;
				}
				m-=k[f[m]];
				if (m>0) cout<<1;
			}
			cout<<endl;
			continue;
		}
		long long op=dfs(0);
		if (op)
		{
			for (i=1;i<=op;i++)
			{
				cout<<d[i];
			}
			cout<<endl;
		}
		else
		{
			cout<<"Impossible"<<endl;
		}
	}
	return 0;
}

