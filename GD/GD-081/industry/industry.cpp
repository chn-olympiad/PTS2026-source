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
	const int N=2010;
	
	int n;
	
	vi e[N];
	
	int nex[N][N];
	
	int cmp(int x,int y)
	{
		if(x==0||y==0)
		{
			if(x==0&&y==0) return 0;
			if(x==0) return -1;
			else return 1;
		}
		for(int i=0;i<=n;++i)
		{
			int P=cmp(nex[x][i],nex[y][i]);
			if(abs(P))
			{
				return P;
			}
		}
		return 0;
	}
	
	void dfs(int cu,int pa)
	{
		rep(i,0,n) nex[cu][i]=0;
		vi now;
		for(int to:e[cu])
		{
			if(to==pa) continue;
			dfs(to,cu);
			now.eb(to);
		}
		sort(now.begin(),now.end(),[](int a,int b)
		{
			return cmp(a,b)==1;
		});
		for(int i=0;i<now.size();++i)
		{
			nex[cu][i]=now[i];
		}
	}
	
	int rnk[N][N];
	
	void solve()
	{
		cin>>n;
		rep(i,1,n-1)
		{
			int x,y;cin>>x>>y;
			e[x].eb(y),e[y].eb(x);
		}
		rep(rt,1,n)
		{
			dfs(rt,0);
			rep(i,1,n) rnk[rt][i]=1;
			rep(i,1,n)
			{
				rep(j,1,n)
				{
					if(cmp(j,i)==1)
					{
						++rnk[rt][i];
					}
				}
			}
		}
		int q;cin>>q;
		rep(lol,1,q)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(rnk[s][t]<=r)
			{
				cout<<1<<'\n';
			}
			else
			{
				cout<<0<<'\n';
			}
		}
	}
} 

namespace Solve2
{
	const int N=200010;
	
	int n;
	
	int du[N],rt;
	
	vi get_p(int s,int t)
	{
		if(s==t) return vi({s});
		if(s==rt) return vi({rt,t});
		if(t==rt) return vi({rt,s});
		return vi({rt,s,t});
	}
	
	int get_rnk(int x,int y)
	{
		if(x==rt)
		{
			if(y==x) return 1;
			else return 2;
		}
		else
		{
			if(y==x) return 1;
			if(y==rt) return 2;
			return 3;
		}
	}
	
	void solve()
	{
		cin>>n;
		rep(i,1,n-1)
		{
			int x,y;cin>>x>>y;
			++du[x],++du[y];	
		} 
		rt=n;
		rep(i,1,n) 
		{
			if(du[i]==n-1)
			{
				rt=i;
			}
		}
		int q;cin>>q;
		rep(lol,1,q)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vi X,Y;
			if(ox) X=get_p(s,t);
			else X=vi({s});
			if(oy) Y=get_p(s,t);
			else Y=vi({t});
			int ans=0;
			for(auto x:X)
			{
				for(auto y:Y)
				{
					if(get_rnk(x,y)<=r)
					{
						++ans;
					}
				}
			}
			cout<<ans<<'\n';
		}
	}
}

void solve()
{
	int cc;
	cin>>cc;
	if(cc==5||cc==6)
	{
		Solve1::solve();
	}
	else if(cc==1)
	{
		Solve2::solve();
	}
} 

bool Med;

int main()
{
	int Tst=clock();
	
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	ios::sync_with_stdio(false),cin.tie(nullptr);
	
	solve();
	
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
