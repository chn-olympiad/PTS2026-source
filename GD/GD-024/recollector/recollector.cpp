#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define vii vector<int>
#define vll vector<ll>
#define pb push_back
#define ppb pop_back
#define mp make_pair
#define fi first
#define sec second
#define pii pair<int,int>
#define vpi vector<pii>
#define qii queue<int>
using namespace std;
const int N=5005,mod=998244353;
bool BEG;
int f[N][N],g[N][N];
int tmp[N],tmp1[N],tmp2[N],siz[N],inv[N],Siz[N];
int head[N],nex[2*N],to[2*N],tot;
int n,T,ans,tid;
vii son[N];
void add_edge(int x,int y){tot++,nex[tot]=head[x],head[x]=tot,to[tot]=y;}
void add(int&x,int y){x+=y;if(x>=mod)x-=mod;}
int Add(int x,int y){x+=y;if(x>=mod)x-=mod;return x;}
void sub(int&x,int y){x-=y;if(x<0)x+=mod;}
int Sub(int x,int y){x-=y;if(x<0)x+=mod;return x;}
ll ksm(ll x,int y){ll z=1;while(y){if(y&1)z=z*x%mod;x=x*x%mod,y>>=1;}return z;}
inline void merge(const int*a,const int*b,int len1,int len2)
{
	for(int i=0;i<=len1+len2;i++)tmp[i]=0;
	for(int i=0;i<=len1;i++)if(a[i])for(int j=0;j<=len2;j++)add(tmp[i+j],1ll*a[i]*b[j]%mod);
}
void dfs(int x,int F)
{
	for(int i=0;i<=n;i++)f[x][i]=g[x][i]=0;
	siz[x]=1,son[x].clear(),g[x][0]=1;
	int Sz=0,del=0;
	for(int i=head[x];i;i=nex[i])
	{
		int y=to[i];
		if(y!=F)
		{
			dfs(y,x),son[x].pb(y),siz[x]+=siz[y];
			for(int j=0;j<=siz[y];j++)if(f[y][j]){Siz[y]=j;break;}
			for(int j=0;j<=siz[y]-Siz[y];j++)tmp1[j]=f[y][j+Siz[y]];
			merge(g[x],tmp1,Sz,siz[y]-Siz[y]),Sz+=siz[y]-Siz[y],del+=Siz[y];
			for(int j=0;j<=Sz;j++)g[x][j]=tmp[j];
		}
	}
	if(son[x].empty()){f[x][1]=1;return ;}
	int s=(int)son[x].size()-1;
	for(int i=0;i<=s;i++)
	{
		int y=son[x][i],res=Sz-(siz[y]-Siz[y]);
		for(int j=0;j<=siz[y]-Siz[y];j++)tmp1[j]=f[y][j+Siz[y]];
		for(int j=0;j<=res;j++)tmp[j]=g[x][j];
		int I=ksm(tmp1[0],mod-2);
		for(int j=0;j<=res;j++)
		{
			int x=tmp[j],lim=min(siz[y]-Siz[y],j);
			for(int k=1;k<=lim;k++)sub(x,1ll*tmp[j-k]*tmp1[k]%mod);
			tmp[j]=1ll*x*I%mod;
		}
		for(int j=0;j<=res;j++)
		{
			for(int k=0;k<=siz[y]-Siz[y];k++)
			{
				const int coef=1ll*tmp1[k]*tmp[j]%mod*inv[j+k+del]%mod*(k+Siz[y])%mod;
				add(ans,1ll*coef*(siz[x]-siz[y]-1)%mod);
				add(f[x][k+1+Siz[y]],coef);
			}
		}
	}
}
bool ND;
int main()
{
//	cerr<<(&BEG-&ND)/1024.0/1024.0;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=0;i<=5000;i++)inv[i]=ksm(i,mod-2);
	scanf("%d%d",&tid,&T);
	while(T--)
	{
		scanf("%d",&n),ans=0;
		for(int i=1;i<=n;i++)head[i]=0,tot=0;
		for(int i=1,x,y;i<n;i++)scanf("%d%d",&x,&y),add_edge(x,y),add_edge(y,x);
		dfs(1,0),printf("%d\n",ans);
	}
}
