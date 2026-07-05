#include<bits/stdc++.h>

namespace LHY
{

using namespace std;

#define rep(i,s,t) for(long long i=(s);i<=(t);++i)
#define per(i,t,s) for(long long i=(t);i>=(s);--i)
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define mtp make_tuple
#define fi first
#define se second
#define db cerr<<"now is:"<<__FUNCTION__<<" on line "<<__LINE__<<'\n'
#define debug cerr<<"now is:"<<__FUNCTION__<<" on line "<<__LINE__<<'\n'

template<typename T> void _fpr(T v){cerr<<v<<'\n';}
template<typename T,typename... Args> void _fpr(T v,Args... args){cerr<<v<<' ';_fpr(args...);}
#define fpr(...) cerr<<"[on line "<<__LINE__<<"] ",_fpr(__VA_ARGS__)

bool Mst;

using LL = long long;
using LD = long double;
using pii = pair<int,int>;
using tiii = tuple<int,int,int>;
using vi = vector<int>;

namespace Solve1
{
	void solve()
	{
		int n,k;string s;cin>>n>>k>>s;
//		s=" "+s;
		rep(lth,1,15)
		{
			rep(S,0,(1<<lth)-1)
			{
				string t;
				rep(i,0,lth-1) 
				{
					if(S&(1<<i)) t.pb('1');
					else t.pb('0');
				}
				bool tag=false;
				rep(i,0,lth-1) 
				{
					if(i+n-1<lth)
					{
						if(t.substr(i,n)==s)
						{
							tag=true;
						}
					}
				}
//				if(tag) fpr(t);
				if(!tag) continue;
				int now=0;
				rep(i,0,lth-1)
				{
					rep(j,i,lth-1)
					{
						if(t.substr(i,j-i+1)<s) ++now;
					}
				}
				if(tag && now==k)
				{
					cout<<t<<'\n';
					return ;
				}
			}
		}
		cout<<"Impossible\n";
	}
}

namespace Solve2
{
	const int M=3010,inf=0x3f3f3f3f;
	
	int st[M];
	bool tt[M];
	
	int dp[M][2];
	pii pre[M][2];
	
	void solve()
	{
		int n,k;string s;cin>>n>>k>>s;
		s=" "+s;
		int B=max(n,k)+5;
		rep(lth,0,B) st[lth]=0;
		rep(lth,0,B) tt[lth]=false;
		rep(lth,1,B)
		{
			LL now=0;
			rep(d,1,n-1)
			{
				now+=max(0ll,lth-d+1); 
			}
			if(now<=k)
			{
				st[lth+1]=now;
				tt[lth+1]=true;
//				fpr(lth+1,now);
			}
		}
		rep(j,0,B) rep(r,0,1) dp[j][r]=inf,pre[j][r]=mp(0,0);
		dp[0][0]=0;
		rep(lth,1,B) if(tt[lth+1])
		{
			rep(j,0,B) 
			{
				rep(r,0,1) 
				{
					if(dp[j][r]==inf) continue;
					if(j+st[lth+1]<=B&&dp[j][r]+lth+1<dp[j+st[lth+1]][r|(lth>=n)])
					{
						dp[j+st[lth+1]][r|(lth>=n)]=dp[j][r]+lth+1;
						pre[j+st[lth+1]][r|(lth>=n)]=mp(j,r);
					}
				}
			}
		} 
		if(dp[k][1]!=inf)
		{
			bool tag=false;
//			fpr(dp[k][1]);
			int x=k,y=1;
			while(x||y)
			{
//				fpr(x,y,dp[x][y]);
				if(tag) cout<<1;
				rep(o,1,dp[x][y]-dp[pre[x][y].fi][pre[x][y].se]-1) cout<<0;
				tie(x,y)=pre[x][y];
				tag=true;
			}
			cout<<'\n';
			return ;
		}
		cout<<"Impossible\n";
	}
}

namespace Solve3
{
	const int N=3010;
	
	bool ck[510][55][510][2];
	
	int add[N][2],nex[N][2];
	
	int minpre(string s1,string s2)
	{
		for(int i=int(s1.length());i>=0;--i)
		{
			string now=s1.substr(int(s1.length())-i,i);
			if(now==s2.substr(0,i))
			{
				return i;
			}
		}
		return 0;
	}
	
	void solve()
	{
		int n,k;cin>>n>>k;
		string s;cin>>s;
		string sori=s;
		s=" "+s;
		string t;
		rep(i,0,n)
		{
			if(i!=0) t.pb(s[i]);
			t.pb('0');
			rep(i,0,int(t.length())-1)
			{
				rep(j,i,int(t.length())-1)
				{
					if(t.substr(i,j-i+1)<s)
					{
						++add[i][0];
					}
				}
			}
			nex[i][0]=minpre(t,sori);
			t.pop_back(); 
			t.pb('1');
			rep(i,0,int(t.length())-1)
			{
				rep(j,i,int(t.length())-1)
				{
					if(t.substr(i,j-i+1)<s)
					{
						++add[i][1];
					}
				}
			}
			nex[i][1]=minpre(t,sori);
			t.pop_back(); 
		}
		rep(p1,0,k) rep(p2,0,n) rep(p3,0,k) rep(r,0,1) ck[p1][p2][p3][r]=false;
		rep(lth,0,k)
		{
			rep(suf,0,n)
			{
				rep(now,0,k)
				{
					rep(g,0,1)
					{
						//add 0
						
						//add 1
						
					}
				}
			}
		}
	}
}

void solve(int type_c)
{
	if(type_c>=1&&type_c<=3)
	{
		Solve1::solve();
	}
	else if(type_c>=4&&type_c<=6)
	{
		Solve2::solve();
	}
	else
	{
		Solve3::solve();
	}
}

bool Med;

int main()
{
	int Tst=clock();
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	ios::sync_with_stdio(false),cin.tie(nullptr);
	
	int c,T;cin>>c>>T;while(T--) solve(c);
	
	int Ted=clock();
	
	cerr<<"T:"<<1.0*(Ted-Tst)/CLOCKS_PER_SEC<<'\n';
	cerr<<"M:"<<(&Mst-&Med)/1024.0/1024.0<<'\n';
	
	return 0;
}

}

int main()
{
	return LHY::main();
}
