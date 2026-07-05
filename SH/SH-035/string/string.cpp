#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
int d[20],e[20],sum,ans,f[2010],dp[2010],dp1[2010][2010],st;
string s;
bool a[210],flag,flag1,flag2;
int main()
{
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
	d[0]=1;
	for(int i=1;i<=20;i++)
		d[i]=2*d[i-1];
	cin>>c>>t;
	for(int t1=1;t1<=t;t1++)
	{
		cin>>n>>k;
		cin>>s;
		for(int i=0;i<n;i++)
			a[i+1]=s[i]-'0';
		if(c<=3)
		{
			for(int i=1;i<=n;i++)
			{
				e[i]=e[i-1]*2+a[i];
			}
			flag=0;
			for(int i=n;i<=15;i++)
			{
				for(int j=1;j<d[i];j++)
				{
					flag1=0;
					for(int u=1;u+n<=i+1;u++)
					{
						if(j/d[i+1-u-n]%d[n]==e[n])
							flag1=1;
					}
					if(!flag1)
						continue;
					sum=0;
					for(int u=1;u<n;u++)
					{
						for(int v=1;u+v<=i+1;v++)
							if(j/d[i+1-v-u]%d[u]<=e[u])
								sum++;
					}
					for(int u=n;u<=i;u++)
					{
						for(int v=1;u+v<=i+1;v++)
							if(j/d[i+1-v-n]%d[n]<e[n])
								sum++;
					}
					if(sum==k)
					{
						flag=1;
						ans=j;
						break;
					}
				}
				if(flag)
				{
					for(int j=i-1;j>=0;j--)
					{
						cout<<ans/d[j];
						ans%=d[j];
					}
					cout<<endl;
					break;
				}
			}
			if(!flag)
			{
				cout<<"Impossible"<<endl;
			}
		}
		else if(c<=6)
		{
			if(n==1)
			{
				cout<<"Impossible"<<endl;
				continue;
			}
			memset(dp,-1,sizeof(dp));
			memset(dp1,0,sizeof(dp1));
			for(int i=1;i<=2002;i++)
				f[i]=i*(i+1)/2;
			for(int i=n;i<=2002;i++)
				f[i]-=(i-n+1)*(i-n+2)/2;
			dp[0]=0;
			for(int i=2002;i>=1;i--)
				if(f[i]<=k)
				{
					st=i;
					break;
				}
			for(int i=st;i>=1;i--)
			{
				for(int j=0;j+f[i]<=k;j++)
					if(dp[j]!=-1)
					{
						if(dp[j+f[i]]==-1||dp[j+f[i]]>dp[j]+i+1)
						{
							for(int u=1;u<=st;u++)
								dp1[j+f[i]][u]=dp1[j][u];
							dp1[j+f[i]][i]++;
							dp[j+f[i]]=dp[j]+i+1;
						}
					}
			}
		//	for(int i=1;i<=k;i++)
			//{
				//cout<<i<<" "<<dp[i]<<endl;
		//	}
			if(dp[k]==-1)
			{
				cout<<"Impossible"<<endl;
				continue;
			}
			dp[k]=-1;
			//cout<<st<<endl;
		//	for(int i=1;i<=k;i++)
			//	cout<<k<<" "<<dp[k]<<endl;
			for(int i=n;i<=st;i++)
				if(dp[k-f[i]]!=-1)
				{
				//	cout<<i<<endl;
					if(dp[k]==-1||dp[k-f[i]]+i+1<dp[k])
					{
						for(int u=1;u<=st;u++)
							dp1[k][u]=dp1[k-f[i]][u];
						dp1[k][i]++;
						dp[k]=dp[k-f[i]]+1+i;
					}
				}
			if(dp[k]==-1)
			{
				cout<<"Impossible"<<endl;
				continue;
			}
			flag2=0;
			for(int i=1;i<=st;i++)
			{
				if(dp1[k][i])
				{
					if(flag2)
						cout<<1;
					else
						flag2=1;
					for(int j=1;j<=dp1[k][i];j++)
					{
						for(int u=1;u<=i;u++)
							cout<<0;
						if(j!=dp1[k][i])
							cout<<1;
					}
				}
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
