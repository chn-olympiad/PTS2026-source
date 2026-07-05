#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
#define ll long long
#define CL(x) memset(x,0,sizeof(x))
#define inv(x) qpow(x,mod-2)
using namespace std;
bool MEM1;
const int N=5010;
const int mod=998244353;
int n,m,s,l,u[N<<1],v[N<<1],first[N],nxt[N<<1],fa[N],tpedge,siz[N],INV[N<<1];
int testid,T,p[N][N],sump[N],len[N],f[N],sum,ans,fmay[N],g[N],tpmay,q[N],tpq;
vector<int>son[N];
vector<int>may[N];
bool book[N];
inline int read()
{
	char x=getchar();
	int ans=0;
	while(x<'0'||x>'9')
		x=getchar();
	while(x>='0'&&x<='9')
	{
		ans=(ans<<1)+(ans<<3)+(x^48);
		x=getchar();
	}
	return ans;
}
void CLEAR()
{
	tpedge=0;
	ans=0;
	for(int i=1;i<=n;i++)
	{
		first[i]=len[i]=0;
		for(int j=1;j<=n;j++)
			p[i][j]=0;
	}
	for(int i=1;i<=n;i++)
		son[i].clear(),may[i].clear();
}
void addedge(int a,int b)
{
	tpedge++;
	u[tpedge]=a,v[tpedge]=b;
	nxt[tpedge]=first[a];
	first[a]=tpedge;
}
int qpow(int x,int k)
{
//	cerr<<x<<endl;
//	return (ll)x*x%mod;
	int ans=1;
	while(k)
	{
		if(k&1)
			ans=(ll)ans*x%mod;
		x=(ll)x*x%mod;
		k>>=1;
	}
	return ans;
}
void add(int &x,int y)
{
	x+=y;
	x=(x>=mod?x-mod:(x<0?x+mod:x));
}
int gcd(int x,int y)
{
	return !y?x:gcd(y,x%y);
}
void outp(int P)
{
	for(int i=1;i<=1000;i++)
	{
		for(int j=1;j<=1000;j++)
		{
			if((ll)i*inv(j)%mod==P)
			{
				printf("%d/%d",i,j);
				return ;
			}
		}
	}
	putchar('0');
}
void pushin_(int x)
{
	sum+=len[x];
	tpq=0;
	for(int i=1;i<=tpmay;i++)
	{
		int y=fmay[i];
		for(int j:may[x])
			if(!book[y+j])
			{
				book[y+j]=1;
				q[++tpq]=y+j;
			}
	}
	for(int i=tpq;i>=1;i--)
	{
		int id=q[i];
		book[id]=0;
		g[id]=0;
		for(int j:may[x])
		{
			if(id<j)
				break;
			add(g[id],(ll)p[x][j]*f[id-j]%mod);
		}
	}
	for(int i=1;i<=tpmay;i++)
		f[fmay[i]]=0;
	tpmay=0;
	for(int i=1;i<=tpq;i++)
	{
		int id=q[i];
		if(g[id])
		{
			f[id]=g[id];
			fmay[++tpmay]=id;
		}
	}
}
bool cmp(int x,int y)
{
	return siz[x]<siz[y];
}
void dfs(int x)
{
	len[x]=siz[x]=1;
	for(int i=first[x];i;i=nxt[i])
	{
		int y=v[i];
		if(y==fa[x])
			continue;
		son[x].push_back(y);
		fa[y]=x;
		dfs(y);
		len[x]=max(len[x],len[y]+1);
		siz[x]+=siz[y];
	}
	sort(son[x].begin(),son[x].end(),cmp);
	if(len[x]==1)
		p[x][1]=1;
	for(int y:son[x])
	{
		for(int i=0;i<=sum;i++)
			f[i]=0;
		fmay[tpmay=1]=0;
		f[0]=1,sum=0;
		for(int z:son[x])
			if(z!=y)
				pushin_(z);
		int P=0;
		for(int j:may[y])
		{
			int S=0;
			for(int qwq=1;qwq<=tpmay;qwq++)
			{
				int k=fmay[qwq];
				add(S,(ll)f[k]*INV[k+j]%mod);
			}
			add(p[x][j+1],(ll)p[y][j]*j%mod*S%mod);
			add(P,(ll)p[y][j]*j%mod*S%mod);
		}
		add(ans,(ll)(1-P+mod)%mod*siz[y]%mod);
	}
	for(int i=1;i<=len[x];i++)
		if(p[x][i])
			may[x].push_back(i);
}
bool MEM2;
int main()
{
	for(int i=1;i<2*N;i++)
		INV[i]=inv(i);
//	cerr<<(&MEM1-&MEM2)/1024.0/1024<<endl;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	testid=read(),T=read();
	for(;T;T--)
	{
		CLEAR();
		n=read();
		for(int i=1;i<n;i++)
		{
			int x=read(),y=read();
			addedge(x,y),addedge(y,x);
		}
		dfs(1);
		printf("%d\n",ans);
	}
}
