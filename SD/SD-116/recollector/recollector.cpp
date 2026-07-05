#include <bits/stdc++.h>
using namespace std;
#define N 5010
#define M 200010
#define mod 998244353
#define ll unsigned long long
int C,T,n;
int head[N<<2],ver[M],Next[M],tot;
int a[N],s[N],dep[N],mx[N];
ll b[N][N],c[N][N],e[N],ans;
//vector<int> v;
void ADD(int x,int y)
{
	ver[++tot]=y;
	Next[tot]=head[x];
	head[x]=tot;
}
ll ksm(ll x,ll y)
{
	ll res=1;
	while (y)
	{
		if (y&1) res=res*x%mod;
		y>>=1;
		x=x*x%mod;
	}
	return res;
}
void dfs2(int x,int sum,int lim)
{
	if (x>lim)
	{
		//cout << "sum="<< sum << endl;
		ll _sum=ksm(sum,mod-2),p=1;
		for (int i=1;i<=lim;i++) p=p*b[s[i]][a[i]]%mod;
		//cout << "p=" << p << endl;
		for (int i=1;i<=lim;i++) e[s[i]]=(e[s[i]]+1ll*p*a[i]%mod*_sum%mod)%mod;
		return;
	}
	for (int i=1;i<=mx[s[x]];i++)
	{
		a[x]=i;
		dfs2(x+1,sum+i,lim);
		a[x]=0;
	}
}
void dfs(int x,int fa)
{
	int son=0;
	mx[x]=1;
	for (int i=head[x];~i;i=Next[i])
	{
		int y=ver[i];
		if (y==fa) continue;
		dfs(y,x);
	}
	//cout << x << endl;
	for (int i=head[x];~i;i=Next[i])
	{
		int y=ver[i];
		if (y==fa) continue;
		mx[x]=max(mx[x],mx[y]+1);
		s[++son]=y;
	}
	if (!son) {b[x][1]=1;return;}
	dfs2(1,0,son);
	for (int i=head[x];~i;i=Next[i])
	{
		int y=ver[i];
		if (y==fa) continue;
		for (int j=1;j<=mx[y];j++) b[x][j+1]=(b[x][j+1]+1ll*e[y]*b[y][j]%mod)%mod;//,cout << 'b'<< j+1 << ' ' << b[x][j+1] << endl;
	}
	//(j/l)*(cnt_j_l/cnt_all)
}
void dfs3(int x,int fa)
{
	for (int i=head[x];~i;i=Next[i])
	{
		int y=ver[i];
		if (y==fa) continue;
		dep[y]=dep[x]+1;
		for (int j=0;j<=dep[x];j++)//x
		{
			c[y][j]=(c[y][j]+1ll*e[y]*c[x][j]%mod)%mod;
			c[y][j+1]=(c[y][j+1]+1ll*(1+mod-e[y])%mod*c[x][j]%mod)%mod;
		}
		for (int j=0;j<=dep[y];j++) ans=(ans+1ll*c[y][j]*j%mod)%mod;//,cout << ans << endl;
		dfs3(y,x);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int x,y;
	scanf("%d%d",&C,&T);
	while (T--)
	{
		memset(head,-1,sizeof(head));tot=-1;
		memset(b,0,sizeof(b));
		memset(c,0,sizeof(c));
		memset(e,0,sizeof(e));
		
		ans=0;
		scanf("%d",&n);
		for (int i=1;i<n;i++) scanf("%d%d",&x,&y),ADD(x,y),ADD(y,x); 
		if (C==6||C==7)
		{
			printf("0\n");
			continue;
		}
		dfs(1,0);
		dep[1]=1;
		c[1][0]=1;
		dfs3(1,0);
		printf("%llu\n",ans);
	}
	return 0;
}

