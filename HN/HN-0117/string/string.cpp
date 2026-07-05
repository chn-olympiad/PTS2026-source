/*
check in last 15min：
1.freopen
2.long long
3.long long overflow
4.array outsize
5.function return value
6.time check
*/
#include<bits/stdc++.h>
using namespace std;
#define int long long
namespace florr
{
	#define rep(i,l,r,k) for(int i=l;i<=r;i+=k)
	#define rrep(i,r,l,k) for(int i=r;i>=l;i-=k)
	#define loop(i,st,ed,nxt) for(int i=st;i!=ed;i=nxt)
	#define fastio ios_base::sync_with_stdio(false),cin.tie(0)
}
constexpr int N=206,M=2005;
int id;
void init()
{
	
}
bitset<M> dp[M][2];
int f[M][M][2];
int tmp[M][2];
void solve()
{
	int n,k;string s;
	cin>>n>>k>>s;s="#"+s;
	if(id==1||id==2||id==3)
	{
		rep(len,1,15,1)
			rep(S,0,(1<<len)-1,1)
			{
				bool flg=0;
				int cnt=0;
				rep(l,0,len-1,1)rep(r,l,len-1,1)
				{
					string st="#";
					rep(i,l,r,1)
						st+=(char)(((S>>i)&1)+'0');
					flg|=(st==s);
					if(st<s)++cnt;
				//	cout<<st<<' ';
				}
				//cout<<cnt<<' '<<flg<<'\n';
				if(cnt==k&&flg)
				{
					string st;
					rep(i,0,len-1,1)
						st+=(char)(((S>>i)&1)+'0');
					cout<<st<<'\n';
					return ;
				}
			}
		cout<<"Impossible\n";
	}
	if(id==4||id==5||id==6)
	{
		memset(dp,0,sizeof dp);
		memset(f,-1,sizeof f);
		dp[0][0][0]=1;
		bool flg=0;
		rep(i,1,2000,1)
		{
			rep(x,1,i,1)rep(y,0,1,1)if(x<n)
			{
				int t=x*(x+1)/2;
				dp[i][y]|=(dp[i-x][y]<<t);
			}
			else
			{
				int t=(n-1)*(x+1)-n*(n-1)/2;
				dp[i][1]|=(dp[i-x][y]<<t);
			}
			if(dp[i][1][k])
			{
				flg=1;
				return ;
			}
		}
			//cout<<i<<' ';
		if(flg)
		{
			rep(i,1,2000,1)cout<<0;
			cout<<'\n';
		}
		else cout<<"Impossible\n";
		
	}
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	fastio;
	int T=1;
	cin>>id>>T;
	init();
	rep(i,1,T,1)
	{
		
		solve();
		
	}
}
