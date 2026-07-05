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
	const int N=310;
	
	int n,m,a[N],b[N];
	
	void solve()
	{
		int all=0;
		cin>>n>>m;
		rep(i,1,n) cin>>a[i];
		rep(i,1,m) cin>>b[i];
		rep(i,1,n)
		{
			all^=a[i];
		}
		if(all==b[1])
		{
			cout<<"Yes\n";
			rep(i,1,n-1)
			{
				cout<<1<<' ';
			}
			cout<<'\n';
		}
		else
		{
			cout<<"No\n";
		}
	}
}

namespace Solve2
{	
	const int N=310;

	int n,m,a[N],b[N],qz[N];

	bool rch[N][N];
	int pre[N][N];

	void solve()
	{
		cin>>n>>m;
		rep(i,1,n) cin>>a[i];
		rep(i,1,n) qz[i]=(qz[i-1]^a[i]);
		rep(i,1,m) cin>>b[i];	
		
		rch[3][3]=true;
		rep(i,4,n)
		{
			rep(j,4,m)
			{
				rep(k,3,i-1) if((i-k)%3==1&&(i-k>=4||i==4)&&rch[k][j-1])
				{
					if((qz[i]^qz[k])==b[j])
					{
						rch[i][j]=true;
						pre[i][j]=k;
					}
				}
			}
		}
		
		if(rch[n][m])
		{
			cout<<"Yes\n";
			int cnt=0;
			int x=n,y=m;
			while(x!=3&&y!=3)
			{
				int lth=x-pre[x][y];
				if(lth>=4)
				{
					lth-=4;
					cout<<2<<' '<<2<<' ';
					cnt+=1;
					while(lth>0)
					{
						cout<<2<<' ';
						cout<<1<<' ';
						cout<<2<<' ';
						lth-=3;
					}
				}
				x=pre[x][y];
				--y;
			}
			rep(i,1,cnt)
			{
				cout<<1<<' ';
			}
			cout<<'\n';
		}
		else 
		{
			cout<<"No\n";
		}
	}
}

namespace Solve3
{
	const int N=310;
	
	int n,m,a[N],b[N];
	
	void solve()
	{
		cin>>n>>m;
		rep(i,1,n) cin>>a[i];
		rep(i,1,m) cin>>b[i];
		
		rep(S,0,(1<<(n-m))-1)
		{
			deque<int> q;
			rep(i,1,n) q.push_back(a[i]);
			rep(i,0,n-m-1)
			{
				if(S&(1<<i)) 
				{
					int x=q.back();
					q.pop_back();
					int y=q.back();
					q.pop_back();
					q.push_front(x^y);
				}
				else
				{
					int x=q.front();
					q.pop_front();
					int y=q.front();
					q.pop_front();
					q.push_back(x^y);
				}
			}
			bool tt=true;
			rep(i,1,m)
			{
				int x=q.front();
				q.pop_front();
				if(x!=b[i])
				{
					tt=false;
				}
			}
			if(tt)
			{
				cout<<"Yes\n";
				rep(i,0,n-m-1)
				{
					if(S&(1<<i))
					{
						cout<<2<<' ';
					}
					else
					{
						cout<<1<<' ';
					}
				}
				cout<<'\n';
				return ;
			}
		}
		
		cout<<"No\n";
	}
}

void solve(int cc)
{
	if(cc==3)
	{
		Solve1::solve();
	}
	else if(cc>=7&&cc<=11)
	{
		Solve2::solve();
	}
	else if(cc==1||cc==2)
	{
		Solve3::solve();
	}
}

bool Med;

int main()
{
	int Tst=clock();
	
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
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
