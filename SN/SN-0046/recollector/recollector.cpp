#include<bits/stdc++.h>
#define ll long long
#define PII pair<int,int>
using namespace std;

template<typename T1,typename T2>
inline void MAX(T1 &a,T2 b) {a=a>b?a:b;}
template<typename T1,typename T2>
inline void MIN(T1 &a,T2 b) {a=a<b?a:b;}

const int N=5010,P=998244353;

inline void add(ll &a,ll b) {a=(a+b)%P;}

ll pw(ll a,ll b)
{
	ll ret=1;
	for (;b;a=a*a%P,b>>=1) if (b&1) ret=ret*a%P;
	return ret;
}

ll inv[N];

int n; 
vector<int> e[N];
int dep[N],sil[N][N],sir[N][N];

ll f[N][N],h[N][N],tmp[N],F[N][N];
ll l[N][N],r[N][N];
void dfs(int x,int f)
{
	int lef=1; dep[x]=1; sil[x][0]=0; sir[x][e[x].size()+1]=0;
	for (int i:e[x]) if (i^f) {lef=0; dfs(i,x); MAX(dep[x],dep[i]+1);}
	l[0][0]=1; r[e[x].size()+1][0]=1;
	
	for (int ii=1;ii<=e[x].size();ii++) 
	{
		if (e[x][ii-1]^f)
		{
			int y=e[x][ii-1];
			sil[x][ii]=sil[x][ii-1]+dep[y];
			for (int i=0;i<=sil[x][ii];i++) l[ii][i]=0;
			for (int i=0;i<=sil[x][ii-1];i++) for (int j=1;j<=dep[y];j++) 
				add(l[ii][i+j],l[ii-1][i]*h[y][j]);
		}
		else 
		{
			sil[x][ii]=sil[x][ii-1];
			for (int i=0;i<=sil[x][ii];i++) l[ii][i]=l[ii-1][i];
		}
	}
	
	for (int ii=e[x].size();ii;ii--) 
	{
		if (e[x][ii-1]^f)
		{
			int y=e[x][ii-1];
			sir[x][ii]=sir[x][ii+1]+dep[y];
			for (int i=0;i<=sir[x][ii];i++) r[ii][i]=0;
			for (int i=0;i<=sir[x][ii+1];i++) for (int j=1;j<=dep[y];j++) 
				add(r[ii][i+j],r[ii+1][i]*h[y][j]);
		}
		else 
		{
			sir[x][ii]=sir[x][ii+1];
			for (int i=0;i<=sir[x][ii];i++) r[ii][i]=r[ii+1][i];
		}
	}
	
	for (int ii=1;ii<=e[x].size();ii++) if (e[x][ii-1]^f)
	{
		int y=e[x][ii-1],zong=sil[x][ii-1]+sir[x][ii+1]; 
		for (int i=0;i<=zong;i++) tmp[i]=0;
		for (int i=0;i<=sil[x][ii-1];i++) for (int j=0;j<=sir[x][ii+1];j++)
			add(tmp[i+j],l[ii-1][i]*r[ii+1][j]);
		for (int j=1;j<=dep[y];j++)
		{
			for (int i=0;i<=zong;i++) 
			{
				ll val=tmp[i]*h[y][j]%P*j%P*inv[i+j]%P;
				add(F[y][j+1],val);
			}
			add(h[x][j+1],F[y][j+1]);
		}
	}
	if (lef) h[x][1]=1;
}

void dfs2(int x,int fa)
{
	for (int y:e[x]) if (y^fa)
	{
		for (int i=1;i<=dep[y];i++) add(h[x][i+1],P-F[y][i+1]);
		for (int i=1;i<=dep[y];i++) add(f[y][i],F[y][i+1]*f[x][i+1]);
		ll val=0;
		for (int i=1;i<=dep[x];i++) add(val,h[x][i]*(f[x][i]+1));
		for (int i=1;i<=dep[y];i++) add(f[y][i],val);
		for (int i=1;i<=dep[y];i++) add(h[x][i+1],F[y][i+1]);
	}
	for (int y:e[x]) if (y^fa) dfs2(y,x);
}

void work()
{
	memset(f,0,sizeof(f));
	memset(h,0,sizeof(h));
	memset(F,0,sizeof(F));
	cin>>n;
	for (int i=1;i<=n;i++) e[i].clear();
	for (int i=1;i<n;i++)
	{
		int u,v; cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,1); 
	dfs2(1,1);
	ll ans=0;
	for (int i=1;i<=n;i++) for (int j=1;j<=dep[i];j++)
		add(ans,f[i][j]*h[i][j]);
	cout<<ans<<"\n";
}

int main()
{
//	freopen("recollector.in","r",stdin);
//	freopen("recollector.out","w",stdout);
	for (int i=0;i<=5000;i++) inv[i]=pw(i,P-2);
	int c,t; cin>>c>>t;
	while (t--) work();

	return 0;
}
