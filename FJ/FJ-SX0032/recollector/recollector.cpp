#include<bits/stdc++.h>
#define ll long long
#define gc getchar
#define R read()
#define pb push_back
using namespace std;
int read()
{
	int x=0,f=1;
	char c=gc();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=gc();}
	while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+c-'0',c=gc();
	return f*x;
}
void write(int x,char xx)
{
	static int st[35],top=0;
	if(x<0) putchar('-'),x=-x;
	do st[++top]=x%10,x/=10;
	while(x);
	while(top) putchar(st[top]+'0'),top--;
	putchar(xx);
}
#define N 5010
#define mod 998244353
int qpow(int x,int y=mod-2)
{
	int num=1;
	while(y)
	{
		if(y&1)num=1ll*num*x%mod;
		x=1ll*x*x%mod,y>>=1;
	}
	return num;
}
vector<int>G[N];
int lp(int x,int y){return x+y>=mod?x+y-mod:x+y;}
void pl(int &x,int y){x=lp(x,y);}
int n,F[N][N],f[N][N],g[N][N],siz[N],P[N],ans,num[N],id[N],mx[N];
int op[N];
void dfs(int x,int fa)
{
	siz[x]=mx[x]=1;
	int tot=0;
	for(int i:G[x])if(i!=fa) dfs(i,x),siz[x]+=siz[i],mx[x]=max(mx[x],mx[i]+1);
	for(int i:G[x])if(i!=fa) num[i]=++tot,id[tot]=i;
	if(siz[x]==1) return F[x][1]=1,void(0);
	for(int i=0;i<=tot+1;i++) for(int j=0;j<=siz[x];j++)f[i][j]=g[i][j]=0;
	f[0][0]=g[tot+1][0]=1;
	for(int i=1;i<=tot;i++) for(int j=1;j<=siz[x];j++) for(int k=1;k<=min(siz[id[i]],j);k++) 
		pl(f[i][j],1ll*f[i-1][j-k]*F[id[i]][k]%mod);
	for(int i=tot;i>=1;i--) for(int j=1;j<=siz[x];j++) for(int k=1;k<=min(siz[id[i]],j);k++) 
		pl(g[i][j],1ll*g[i+1][j-k]*F[id[i]][k]%mod);
	for(int i=1;i<=tot;i++) 
	{
		for(int j=0;j<=siz[x];j++) op[j]=0;
		for(int j=0;j<=siz[x];j++) for(int k=0;k+j<=siz[x];k++) pl(op[k+j],1ll*f[i-1][j]*g[i+1][k]%mod);
		for(int j=2;j<=siz[x];j++) if(F[id[i]][j-1])
		{
			int MD=0,Esum=0;
			for(int k=0;k<=siz[x];k++) pl(Esum,1ll*op[k]*qpow(k+j-1)%mod);
			MD=1ll*Esum*F[id[i]][j-1]%mod*(j-1)%mod;
			pl(F[x][j],MD),pl(P[id[i]],MD);
		}
	}
}
void fzs(int x,int fa,int sum)
{
	P[x]=lp(1ll,mod-P[x]),pl(ans,lp(sum,P[x]));
	for(int i:G[x])if(i!=fa)fzs(i,x,lp(sum,P[x]));
}
void solve()
{
	n=R,ans=0;
	for(int i=0;i<=n;i++)G[i].clear(),P[i]=0;
	for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)f[i][j]=g[i][j]=F[i][j]=0;
	for(int i=1,x,y;i<n;i++)x=R,y=R,G[x].pb(y),G[y].pb(x);
	dfs(1,0),P[1]=1,fzs(1,0,0),write(ans%mod,'\n');
}
int OPP,T=1;
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	OPP=R,T=R;
	while(T--) solve();
	return 0;
}
