#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
int c,t;
int n,k;
string s;
bool flg=0;
string ans;
int lim;
void dfs(int x,string v)
{
	if(flg) return;
	if(x==lim+1)
	{
		bool fg=0;
		rep(i,0,lim-n)
		{
			if(v.substr(i,n)==s)
			{
				fg=1;break;
			}
		}
		if(!fg) return;
		int cnt=0;
		rep(i,0,lim-1)
		{
			rep(j,i,lim-1)
			{
				if(v.substr(i,j-i+1)<s) ++cnt;
			}
		}
		if(cnt==k)
		{
			ans=v;flg=1;return;
		}
		return;
	}
	string tp=v;
	v=tp+'0';
	dfs(x+1,v);
	v=tp+'1';
	dfs(x+1,v);
}
typedef pair<int,int> pii;
int dp[200010];
pii lst[200010];
int f(int x)
{
	if(x<=n-1) return x*(x+1)/2;
	else return (2*x-n+2)*(n-1)/2;
}
int ot[200010];
int cnt=0;
void qaq(int x)
{
	if(lst[x].first==-1)
	{
		ot[++cnt]=lst[x].second;
		return;
	}
	ot[++cnt]=lst[x].second;
	qaq(lst[x].first);
}
signed main()
{
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		cin>>s;
		flg=0;
		memset(dp,0,sizeof(dp));
		memset(ot,0,sizeof(ot));
		cnt=0;
		rep(i,1,10000) lst[i]={-1,-1};
		if(c>=1&&c<=3)
		{
			rep(i,n,15) 
			{
				lim=i;
				dfs(1,"");
				if(flg)
				{
					cout<<ans<<endl;
					break;
				}
			}
			if(!flg)
			{
				cout<<"Impossible"<<endl;
			}
		}
		else if(c>=4&&c<=6||(c==0))
		{
			int p=2000;
			memset(dp,0x3f,sizeof(dp));
			rep(j,n,2000) dp[(2*j-n+2)*(n-1)/2]=j,lst[(2*j-n+2)*(n-1)/2]=(pii){-1,j};
			rep(i,1,2000)
			{
				rep(j,0,5000)
				{
					if(j+f(i)<=10000)
					{
						if(dp[j]+i+1<dp[(j+f(i))]) lst[j+f(i)]=(pii){j,i};
						dp[j+f(i)]=min(dp[j+f(i)],dp[j]+i+1);
					}
				}
			}
			if(dp[k]<=10000)
			{
				//cout<<dp[k]<<endl;
				cnt=0;
				qaq(k);
				rep(i,1,cnt)
				{
					if(i!=1) cout<<"1";
					rep(j,1,ot[i]) cout<<"0";
				}
				cout<<endl;
			}
			else
			{
				cout<<"Impossible"<<endl;
			}
		}
	}
}
