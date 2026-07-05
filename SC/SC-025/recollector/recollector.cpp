#include<bits/stdc++.h>

#define int long long

#define rep(i,a,b) for(int i=(a);i<=(b);++i)

#define per(i,a,b) for(int i=(a);i>=(b);--i)

#define pb push_back

using namespace std;

const int N=5e3+10,mod=998244353;

bool MS;int id,used;

int qpow(int a,int b){int res=1;while(b){if(b&1)res=res*a%mod;a=a*a%mod;b>>=1;}return res;}

int inv[N];

int f[N][N];

int dep[N];

vector<int>edge[N];

int n;

int p[N];//背包

int ls[N];//背包

int sz[N];

int ans;

void dfs(int u,int fa)

{
	
	int wson=0;
	
	dep[u]=1;
	
	sz[u]=1;
	
	for(auto v:edge[u])
		
		if(v!=fa)
			
		{
			
			dfs(v,u);
			
			sz[u]+=sz[v];
			
			dep[u]=max(dep[u],dep[v]+1);
			
			if(dep[v]+1==dep[u])wson=v;
			
		}
	
	if(!wson)
		
	{
		
		//叶子
		
		f[u][1]=1;
		
		return;
		
	}
	
	else
		
	{
		
		memset(p,0,sizeof p);
		
		p[0]=1;
		
		int sum=0;
		
		for(auto v:edge[u])
			
			if(v!=fa&&v!=wson)
				
			{
				
				rep(i,0,sum+dep[v])ls[i]=0;
				
				per(i,sum,0)
				
				rep(j,1,dep[v])
				
				(ls[i+j]+=p[i]*f[v][j])%=mod;
				
				rep(i,0,sum+dep[v])p[i]=ls[i];
				
				sum+=dep[v];
				
			}
		
		rep(i,0,sum)
		if(p[i])
		rep(j,1,dep[wson])
		
		{
			
			(f[u][j+1]+=p[i]*f[wson][j]%mod*j%mod*inv[i+j])%=mod;
			
			(ans+=p[i]*f[wson][j]%mod*j%mod*inv[i+j]%mod*(sz[u]-sz[wson]-1))%=mod;
			
		}
		
		for(auto v:edge[u])
			
			if(v==wson)
				
			{
				
				rep(i,0,sum+dep[v])ls[i]=0;
				
				per(i,sum,0)
				
				rep(j,1,dep[v])
				
				(ls[i+j]+=p[i]*f[v][j])%=mod;
				
				rep(i,0,sum+dep[v])p[i]=ls[i];
				
				sum+=dep[v];
				
			}
		
		for(auto v:edge[u])
			
			if(v!=fa&&v!=wson)
				
			{
				
				rep(i,0,sum)ls[i]=0;
				
				int st=0;
				
				rep(j,0,sum)
				
				{
					
					if(f[v][j])
						
					{
						
						st=j;
						
						break;
						
					}
					
				}
				
				rep(i,st,sum+st)
				
				{
					
					int res=0;
					
					rep(j,st+1,min(dep[v],i))(res+=ls[i-j]*f[v][j])%=mod;
					
					ls[i-st]=(p[i]-res+mod)*qpow(f[v][st],mod-2)%mod;
					
				}
				
				rep(i,0,sum)
				if(ls[i])
				{
					
					rep(j,1,dep[v])
					
					{
						
						(f[u][j+1]+=ls[i]*f[v][j]%mod*j%mod*inv[i+j])%=mod;
						
						(ans+=ls[i]*f[v][j]%mod*j%mod*inv[i+j]%mod*(sz[u]-sz[v]-1))%=mod;
						
					}
					
				}
				
			}
		
	}
	
}

void solve()

{
	
	ans=0;
	
	cin>>n;
	
	rep(i,1,n)edge[i].clear();
	
	memset(f,0,sizeof f);
	
	rep(i,2,n)
	
	{
		
		int u,v;
		
		cin>>u>>v;
		
		edge[u].pb(v);
		
		edge[v].pb(u);
		
	}
	
	dfs(1,0);
	
	cout<<ans<<'\n';
	
}

bool MT;

signed main()

{
	
	freopen("recollector.in","r",stdin);
	
	freopen("recollector.out","w",stdout);
	
	ios::sync_with_stdio(0);
	
	cin.tie(0);
	
	cout.tie(0);
	
	rep(i,1,N-1)
	
	inv[i]=qpow(i,mod-2);
	
	int T=1;
	
	cin>>id>>T;
	
	while(T--)
		
		solve();
	
	
}

/*



讨论每个轻边的贡献，设 $f_{i,j}$ 表示i子树内重链长度为j的概率。



统计答案就是，在转移的时候，所有轻子树sz之和乘上转移的概率。直接贡献到答案即可。



问题是，如何转移？



首先，转移的概率和长度强挂钩。我们计算一个贡献的时候，



显然的是，我们可以 $O(n^2)$ 地求出总共选择了长度为tot的概率。那么我们退背包可以特判长儿子做到 n^2。



退完之后，我们直接分讨选择的长度和总长度。轻儿子总 n^2



长儿子呢？我们枚举外边的长度。这个复杂度分析用背包合并来看。

* 

* 0 1

19

7 10

14 3

17 9

13 7

13 15

2 1

14 6

11 5

17 7

7 16

12 3

18 13

2 8

18 8

15 14

7 4

1 19

5 9

18

16 13

3 6

9 1

2 1

12 1

11 4

7 17

8 6

8 12

2 4

11 17

14 15

5 6

10 7

7 13

13 14

18 8

19

5 18

15 2

6 13

12 1

2 8

19 18

7 19

18 14

19 17

6 2

16 19

15 5

12 10

11 3

10 9

4 12

8 12

11 12

18

3 5

15 11

17 1

10 7

16 4

10 16

1 2

8 4

4 14

13 15

9 10

11 5

7 2

13 4

14 12

15 18

6 8

*/

/*



样例，极限数据



corner case



代码版本



*/