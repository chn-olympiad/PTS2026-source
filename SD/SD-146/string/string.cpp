#include <bits/stdc++.h>
using namespace std;
#define int long long
int c,t,n,k;
string s,dp[2005],dp2[2005];
int dpl[2005];
int f_(int x,int y)
{
	if (x<y)
	{
		return x*(x+1)/2;
	}
	else
	{
		return y*(y-1)/2+(x-y)*y;
	}
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while (t--)
	{
		int f=0;
		cin>>n>>k>>s;
		if (c>=4&&c<=6)
		{
			if (n==1||k<n*(n+1)/2-1)
			{
				cout<<"Impossible\n";
				continue;
			}
			memset(dpl,0x3f,sizeof(dpl));
			for (int i=0;i<=n;i++)
			{
				dp[i]="";
			}
			dpl[0]=0;
			for (int i=0;n*(n+1)/2-1+i*(n-1)<=k;i++)
			{
				dp[n*(n+1)/2-1+i*(n-1)]=s;
				dpl[n*(n+1)/2-1+i*(n-1)]=s.length();
				s=s+"0";
			}
			for (int i=n;i<=k;i++)
			{string s2="";
				if (dpl[i]==0x3f3f3f3f3f3f3f3f)
				{
					for (int j=1;j<n&&i-f_(j,n)>=n*(n+1)/2-1;j++)
					{
						s2+="0";
						if (dpl[i]>dpl[i-f_(j,n)]+1+j)
						{
							dpl[i]=dpl[i-f_(j,n)]+1+j;
							dp[i]=dp[i-f_(j,n)]+"1"+s2;
						}
					}
				}
				//cout<<i<<' '<<dp[i]<<'\n';
			}
			cout<<(dp[k])<<'\n';
			continue; 
		}
		for (int x=n;x<=15;x++)
		{
			for (int i=0;i<(1<<x);i++)
			{
				string s2="";
				
				int y=i;
				for (int j=0;j<x;j++)
				{
					s2+=(char)(y%2+48);
					y/=2;
				}
				
				int cnt=0,cnt2=0;
				for (int a=0;a<x;a++)
				{
					string s2_="";
					int f2=0;
					for (int b=a;b<x;b++)
					{
						
						s2_+=s2[b];
						if (f2==1)
						{
							cnt++;
							continue;
						}
						if (s2[b]<s[b-a])
						{
							f2=1;
							cnt++;
						}
						if (s2[b]>s[b-a])
						{
							break;
						}
						if (s2[b]==s[b-a]&&b-a+1<n)
						{
							cnt++;
						}
						if (b-a+1==n&&s2_==s)
						{
							cnt2++;
						}
					}
					
				}
				if (cnt==k&&cnt2)
				{
					cout<<s2<<'\n';
					f=1;
					break;
				}
			}
			if (f)
			{
				break;
			}
			
		}
		if (f==0)
		{
			cout<<"Impossible\n";
		}
	}
	return 0;
}
