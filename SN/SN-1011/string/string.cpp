#include<bits/stdc++.h>
#define ll long long 
#define maxn 5005 
using namespace std;
ll c,T,n,k,flag,num[maxn],dp[maxn][2];
pair<ll,ll> pre[maxn][2];
string t;
void cal(string s)
{
	for(int i=0;i<=n;i++)
	{
		if(i+t.size()>n) return;
		string tt=s.substr(i,t.size()); if(tt==t) break;
	}
	ll num=0;
	for(int l=0;l<n;l++)
	{
		string tt="";
		for(int r=l;r<n;r++)
		{
			tt+=s[r]; if(tt<t) num++;
		}
	}
	if(num==k) cout<<s<<"\n",flag=1;
}
void dfs(ll now,string s)
{
	if(flag) return;
	if(now==n+1) {cal(s); return;}
	dfs(now+1,s+'0'); dfs(now+1,s+'1');
}
void out(ll x,ll y)
{
	if(!x) return;
	out(x-num[pre[x][y].first],pre[x][y].second);
	for(int i=1;i<=pre[x][y].first;i++) cout<<'0';
	if(x^k) cout<<'1';
}
int main()
{
	ios::sync_with_stdio(false); cin.tie(0);
	freopen("string.in","r",stdin); freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>k>>t;
		if(c<=3)
		{
			flag=0; while(n<=15) dfs(1,""),n++;
			if(!flag) cout<<"Impossible\n";
		}
		else if(c<=6)
		{
			if(k<(n+1)*n/2-1) cout<<"Impossible\n";
			else
			{
				for(int i=1;i<maxn;i++)
				{
					if(i<n-1) num[i]=(i+1)*i/2;
					else num[i]=(i-n+2)*(n-1)+(n-1)*(n-2)/2;
				}
				dp[0][0]=0; dp[0][1]=1e18;
				for(int i=1;i<maxn;i++)
				{
					dp[i][0]=dp[i][1]=1e18;
					for(int j=1;j<=i&&num[j]<=i;j++)
					{
						if(dp[i][0]>dp[i-num[j]][0]+j+1)
						{
							dp[i][0]=dp[i-num[j]][0]+j+1;
							pre[i][0]={j,0};
						}
						if(dp[i][1]>dp[i-num[j]][1]+j+1)
						{
							dp[i][1]=dp[i-num[j]][1]+j+1;
							pre[i][1]={j,1};
						}
						if(j>=n&&dp[i][1]>dp[i-num[j]][0]+j+1)
						{
							dp[i][1]=dp[i-num[j]][0]+j+1;
							pre[i][1]={j,0};
						}
					}
				}
				ll x=k,y=1; out(x,y); cout<<"\n";
			}
		}
	}
	return 0;
}
