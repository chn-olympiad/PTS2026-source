#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second

using namespace std;
const int N=5e3+10;
const int mod=998244353;

int n,ans,siz[N],inv[N],la[N],ne[N];
int dp[N][N],fl[N][N],fr[N][N],fnw[N];
vector<int> vt[N];

inline void add(int &x,ll y) {x=(x+y)%mod;}

void dfs(int x,int fa)
{
	siz[x]=1;
	if(vt[x].size()==1&&vt[x][0]==fa) {dp[x][1]=1; return;}
	
	for(auto a:vt[x]) if(a!=fa) dfs(a,x),siz[x]+=siz[a];
	
	int qwq=0;
	for(auto a:vt[x]) if(a!=fa) la[a]=qwq,qwq=a;
	qwq=0;
	for(int nw=vt[x].size()-1;nw>=0;--nw)
	{
		int a=vt[x][nw];
		if(a!=fa) ne[a]=qwq,qwq=a;
	}
	for(auto a:vt[x]) if(a!=fa) qwq=a;
	
	for(auto a:vt[x])
		if(a!=fa)
		{
			for(int i=1;i<=siz[x];++i)
				for(int j=1;j<=i;++j) 
					add(fl[a][i],1ll*fl[la[a]][i-j]*dp[a][j]);
		}
	for(int nw=vt[x].size()-1;nw>=0;--nw)
	{
		int a=vt[x][nw];
		if(a!=fa)
		{
			for(int i=1;i<=siz[x];++i)
				for(int j=1;j<=i;++j)
					add(fr[a][i],1ll*fr[ne[a]][i-j]*dp[a][j]);
		}
	}
	
	for(auto a:vt[x])
		if(a!=fa)
		{
			for(int i=0;i<=n;++i) fnw[i]=0;
			for(int i=0;i<=n;++i)
				for(int j=0;i+j<=n;++j)
					add(fnw[i+j],1ll*fl[la[a]][i]*fr[ne[a]][j]);
			for(int j=1;j<=siz[a]+1;++j)
			{
				int res=0;
				for(int k=0;k<=siz[x];++k)
					add(res,1ll*fnw[k]*(j-1)%mod*inv[k+j-1]);
				add(dp[x][j],1ll*dp[a][j-1]*res);
				add(ans,1ll*dp[a][j-1]*res%mod*(siz[x]-siz[a]-1));
			}
		}
}

inline void solve()
{
	cin>>n; int u,v,fla=1; dp[0][0]=fl[0][0]=fr[0][0]=1;
	for(int i=1;i<n;++i)
	{
		cin>>u>>v; if(u!=i||v!=i+1) fla=0;
		vt[u].push_back(v);
		vt[v].push_back(u);
	}
	if(fla) {cout<<"0\n"; return;}
	dfs(1,0); cout<<ans<<"\n";
}

inline void clean()
{
	ans=0;
	for(int i=1;i<=n;++i) vt[i].clear();
	for(int i=1;i<=n;++i) siz[i]=la[i]=ne[i]=0;
	for(int i=1;i<=n;++i)
		for(int j=1;j<=n;++j)
			dp[i][j]=fl[i][j]=fr[i][j]=0;
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int c,t; cin>>c>>t; inv[0]=inv[1]=1;
	for(int i=2;i<N;++i) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	while(t--) solve(),clean();
	return 0;
}
//这样你的心绪便可以存活千年