#include<bits/stdc++.h>
#define int long long
#define mp make_pair
#define fi first
#define se second
#define pb push_back
#define pir pair<int,int>
using namespace std;
inline int re()
{
	char c=getchar();
	int x=0,f=1;
	while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*f;
}
int C,T;
void clear();
const int N=5010,MOD=998244353;
void add(int &a,int b){a+=b;if(a>=MOD) a-=MOD;}
int fac[N],ny[N],invn[N];
int qpow(int a,int b=MOD-2)
{
	int mul=1;
	while(b)
	{
		if(b&1) mul=mul*a%MOD;
		b>>=1;a=a*a%MOD;
	}
	return mul;
}
void init()
{
	int up=5005;
	fac[0]=ny[0]=1;for(int i=1;i<=up;i++) fac[i]=fac[i-1]*i%MOD;
	ny[up]=qpow(fac[up]);
	for(int i=up-1;i>=1;i--) ny[i]=ny[i+1]*(i+1)%MOD;
	for(int i=1;i<=up;i++) invn[i]=fac[i-1]*ny[i]%MOD;
	return;
}

int n;
vector<int> g[N];
int dp[N][N];
int sz[N],depth[N],maxdep[N];

bool cmp(pir a,pir b)
{
	if(a.fi==b.fi) return a.se<b.se;
	return a.fi>b.fi;
}
int pre[N][N],suf[N][N],tmp[N];
int ans;
void dfs(int x,int fa)
{
	maxdep[x]=depth[x]=depth[fa]+1;
	sz[x]=1;
	if(g[x].size()==0||(g[x].size()==1&&g[x][0]==fa))
	{
		dp[x][1]=1;
		return;
	}
	vector<int> s;s.clear();s.pb(-100);
	for(int i=0;i<g[x].size();i++)
	{
		int y=g[x][i];
		if(y==fa) continue;
		dfs(y,x);
		maxdep[x]=max(maxdep[x],maxdep[y]);
		sz[x]+=sz[y];
		s.pb(y);
	}
	
	int len=s.size()-1;
	pre[0][0]=1;
	int sumdep=0;
	for(int i=1;i<=len;i++)
	{
		int y=s[i];
		for(int j=0;j<=sumdep;j++) for(int k=0;k<=maxdep[y]-depth[x];k++) add(tmp[j+k],pre[i-1][j]*dp[y][k]%MOD);
		sumdep+=maxdep[y]-depth[x];
		for(int j=0;j<=sumdep;j++) pre[i][j]=tmp[j],tmp[j]=0;
	}
//	if(x==1)
//	{
//		cout<<"****"<<endl;
//		for(int i=1;i<=2;i++)
//		{
//			for(int j=0;j<=5;j++) cout<<pre[i][j]<<' ';cout<<endl;
//		}
//	}
	suf[len+1][0]=1;
	sumdep=0;
	for(int i=len;i>=1;i--)
	{
		int y=s[i];
		for(int j=0;j<=sumdep;j++) for(int k=0;k<=maxdep[y]-depth[x];k++) add(tmp[j+k],suf[i+1][j]*dp[y][k]%MOD);
		sumdep+=maxdep[y]-depth[x];
		for(int j=0;j<=sumdep;j++) suf[i][j]=tmp[j],tmp[j]=0;
	}
	
	for(int i=1;i<=len;i++)
	{
		int y=s[i];
		int p=0;
		for(int j=0;j<=sz[x];j++) for(int k=0;k<=j;k++) add(tmp[j],pre[i-1][k]*suf[i+1][j-k]%MOD);
//		if(x==1&&y==2)
//		{
//			cout<<"tmp"<<endl;
//			for(int j=0;j<=100;j++) cout<<tmp[j]<<' ';cout<<endl;
//		}
		for(int j=1;j<=maxdep[y]-depth[x];j++)
		{
			for(int k=j;k<=sz[x];k++)
			{
				int buf=j*dp[y][j]%MOD*invn[k]%MOD*tmp[k-j]%MOD;
//				if(x==1&&y==2) cout<<"CALCDP "<<j<<' '<<k<<' '<<buf<<endl;
				add(p,buf);
				add(dp[x][j+1],buf);
			}
		}
		for(int j=0;j<=sz[x];j++) tmp[j]=0;
		add(ans,p*(sz[x]-1-sz[y])%MOD);
	}
	for(int i=0;i<=len+1;i++)
		for(int j=0;j<=sz[x];j++)
			pre[i][j]=suf[i][j]=0;
	return;
}
void work()
{
	clear();
	n=re();
	for(int i=1,x,y;i<n;i++)
	{
		x=re();y=re();
		g[x].pb(y);
		g[y].pb(x);
	}
	dfs(1,0);
	printf("%lld\n",ans);
	return;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	C=re();T=re();
	while(T--) work();
	return 0;
}
void clear()
{
	ans=0;
	for(int i=1;i<=n;i++)
	{
		g[i].clear();
		sz[i]=depth[i]=maxdep[i]=tmp[i]=0;
		for(int j=1;j<=n;j++) dp[i][j]=pre[i][j]=suf[i][j]=0;
	}
	return;
}

