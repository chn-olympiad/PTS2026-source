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

const int N=5010,mod=998244353;

int n;

vi e[N],f[N];

int dp[N][N],pre[N][N],suf[N][N],mem[N];

/*
dp 到当前节点，长度为 k 的概率

pre 当前节点的父节点，到其那里的前缀和
suf 后缀和 

mem 临时 
*/

void add(int& x,int y)
{
	x=(x+y>=mod?x+y-mod:x+y);
}

int inc(int x)
{
	return x>=mod ? x-mod : x;
}

int qp(int a,int p)
{
	int b=a,c=1,res=1;
	for(;c<=p;c<<=1,b=1ll*b*b%mod)
	{
		if(c&p) res=1ll*res*b%mod;	
	} 
	return res;
}

int inv(int x)
{
	return qp(x,mod-2);
}

int dth[N],fa[N],maxd[N],mempredth[N],memsufdth[N],sufori[N],invn[N],ans[N];

void dfs1(int cu,int pa)
{
	dth[cu]=dth[pa]+1;
	maxd[cu]=dth[cu];
	fa[cu]=pa;
	for(int to:e[cu])
	{
		if(to==pa) continue;
		dfs1(to,cu);
		maxd[cu]=max(maxd[cu],maxd[to]);
	}
//	fpr(cu,maxd[cu]);
}

void dfs2(int cu,int pa)
{
	int ori=0,predth=0;
	
	for(int to:e[cu])
	{
		if(to==pa) continue;
		dfs2(to,cu);
	}
	
	for(int to:e[cu])
	{
		if(to==pa) continue;
		for(int i=0;i<=predth;++i)
		{
			for(int j=0;j<=maxd[to];++j)
			{
				add(pre[to][i+j],1ll*pre[ori][i]*dp[to][j]%mod);
			}
		}
		predth+=maxd[to];
		mempredth[to]=predth;
		ori=to;
	}
	
	ori=0;
	int sufdth=0;
	
	for(int to:f[cu])
	{
		if(to==pa) continue;
		for(int i=0;i<=sufdth;++i)
		{
			for(int j=0;j<=maxd[to];++j)
			{
				add(suf[to][i+j],1ll*suf[ori][i]*dp[to][j]%mod);
			}
		}
		sufdth+=maxd[to];
		memsufdth[to]=sufdth;
		sufori[to]=ori;
		ori=to;
	}
	
	bool tt=false;
	
	int pp=0;
	for(int kk=0;kk<e[cu].size();++kk)
	{	
		int to=e[cu][kk];
		
		if(to==pa) continue;
		
//		fpr(cu,to);
		
		tt=true;
		
		int ss=sufori[to];
		/*
		如果直接取后面有可能取到父亲 
		*/
		
		int ppdth=mempredth[pp];
		int ssdth=memsufdth[ss];
		
//		fpr("mess:",to,pp,ppdth,ss,ssdth);
		
		rep(i,0,n) mem[i]=0;
		
		rep(i,0,ppdth)
		{
			rep(j,0,ssdth)
			{
				add(mem[i+j],1ll*pre[pp][i]*suf[ss][j]%mod);
			}
		}
		
//		rep(i,0,ppdth+ssdth) fpr(i,mem[i]);
		
		rep(now,0,maxd[to])
		{
			rep(i,0,ppdth+ssdth)
			{
				int P=1ll*dp[to][now]*mem[i]%mod*now%mod*invn[now+i]%mod;
				
//				fpr(cu,to,now,i,P,dp[to][now],mem[i],now,invn[now+i]);
				
				add(ans[to],P);
				add(dp[cu][now+1],P);
			}
		}
		
		pp=to;
	} 
	
	if(!tt) dp[cu][1]=1;
}

void dfs3(int cu,int pa)
{
	add(ans[cu],ans[pa]);
	for(int to:e[cu])
	{
		if(to==pa) continue;
		dfs3(to,cu);
	}
}

void solve()
{
	cin>>n;
	
	//init
	
	rep(i,1,n) e[i].clear(),e[i].shrink_to_fit();
	rep(i,1,n) f[i].clear(),f[i].shrink_to_fit();
	rep(i,1,n) rep(j,1,n) dp[i][j]=0;
	rep(i,1,n) rep(j,1,n) pre[i][j]=0;
	rep(i,1,n) rep(j,1,n) suf[i][j]=0;
	rep(i,0,n) dth[i]=0;
	rep(i,0,n) fa[i]=0;
	rep(i,0,n) maxd[i]=0;
	rep(i,0,n) mempredth[i]=0;
	rep(i,0,n) memsufdth[i]=0;
	rep(i,0,n) mem[i]=0;
	rep(i,0,n) ans[i]=0;
	
	rep(i,1,n) invn[i]=inv(i);
	
	//end_init
	
	rep(i,1,n-1)
	{
		int x,y;cin>>x>>y;
		e[x].eb(y);
		e[y].eb(x);
	}
	
	rep(i,1,n)
	{
		f[i]=e[i];
		reverse(f[i].begin(),f[i].end());
	}
	
	dfs1(1,0);
	
	dp[0][0]=1;
	pre[0][0]=1;
	suf[0][0]=1;
	rep(i,1,n) maxd[i]-=dth[i]-1;
	
//	rep(i,1,n) fpr(i,maxd[i]);
	
	dfs2(1,0);
	
//	rep(i,1,n) fpr(i,ans[i]); 
	
	int allans=0;
	
	rep(i,1,n) ans[i]=inc(1-ans[i]+mod);
	
	ans[1]=0;
	
	dfs3(1,0);
	
	rep(i,1,n) add(allans,ans[i]);
//	rep(i,1,n) fpr(ans[i]);
	
//	rep(i,1,n) rep(j,0,maxd[i]) fpr("dp:",i,j,dp[i][j]); 
//	rep(i,1,n) fpr("dth",i,mempredth[i],memsufdth[i]);
	
	allans=(allans+mod)%mod;
	
	cout<<allans<<'\n';
}

bool Med;

int main()
{
	int Tst=clock();
	
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	ios::sync_with_stdio(false),cin.tie(nullptr);
	
	int c,T;cin>>c>>T;while(T--) solve();
	 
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
/*
0 1
7
1 2
2 3
1 4
4 5
4 6
6 7

10:10 
*/
