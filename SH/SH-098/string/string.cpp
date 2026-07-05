#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 2010
#define B 1000000
#define mod 998244353
int t,k,a[N],dp[2][N],l[2][N];
string p,ans;
void dfs(int pos,string s)
{
	if(ans!="") return;
	if(pos==t+1)
	{
		int cnt=0,f=0;
		for(int i=0;i<=t-1;i++)
		{
			string c="";
			for(int j=i;j<=t-1;j++)
			{
				c+=s[j];
				if(c<p) cnt++;
				if(c==p) f=1;
				if(cnt>k) return;
			}
		}
		if(cnt==k&&f==1) ans=s;
		return;
	}
	dfs(pos+1,s+"0");
	dfs(pos+1,s+"1");
}
void pr(int x)
{
	while(x--) cout<<0;
}
signed main ()
{
//	ios::sync_with_stdio(false);
//	cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int cc,tt;
	cin>>cc>>tt;
	if(cc<=3)
	{
		while(tt--)
		{
			ans="";
			int n;
			cin>>n>>k>>p;
			for(int i=n;i<=15;i++)
			{
				t=i;
				dfs(1,"");
				if(ans!="")
				{
					cout<<ans<<endl;
					break;
				}
			}
			if(ans=="") cout<<"Impossible"<<endl;
		}
	}
	else if(4<=cc&&cc<=6)
	{
		while(tt--)
		{
			int n;
			cin>>n>>k>>p;
			for(int i=1;i<=k;i++)
			{
				if(i<=n-1) a[i]=i*(i+1)/2;
				else a[i]=(n-1)*(2*i+2-n)/2;
			}
			dp[0][0]=0;
			dp[1][0]=1e12;
			for(int i=1;i<=k;i++)
			{
				dp[0][i]=1e12;
				dp[1][i]=1e12;
				for(int j=1;j<=k;j++)
				{
					if(a[j]>i) break;
					if(j<n&&dp[0][i-a[j]]+j<dp[0][i])
					{
						dp[0][i]=dp[0][i-a[j]]+(j+1);
						l[0][i]=j;
					}
					if(j>=n&&dp[0][i-a[j]]+j<dp[1][i])
					{
						dp[1][i]=dp[0][i-a[j]]+(j+1);
						l[1][i]=j;
					}
					if(dp[1][i-a[j]]+j<dp[1][i])
					{
						dp[1][i]=dp[1][i-a[j]]+(j+1);
						l[1][i]=j+B;
					}
				}
			}
			if(dp[1][k]>1e9) cout<<"Impossible"<<endl;
			else
			{
				int f=1;
				while(k)
				{
					//cout<<k<<" "<<l[f][k]<<" "<<a[l[f][k]%B]<<endl;
					if(l[f][k]>B)
					{						
						pr(l[f][k]-B);
						k-=a[l[f][k]-B];
					}
					else
					{
						pr(l[f][k]);
						k-=a[l[f][k]];
						f=0;
					}
					if(k==0) break;
					cout<<1;
				}
				cout<<endl;
			}
		}
	}
	return 0;
}
//30
