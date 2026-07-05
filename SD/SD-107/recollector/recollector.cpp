#include<bits/stdc++.h>
using namespace std;
const int maxn=5e3,md=998244353;
struct edg
{
	int nxt,t;
}e[maxn+5<<1];
int b[maxn+10],fst[maxn+10],sz[maxn+10],c,cnt,n,t,u,v;
bool bz[maxn+10];
long long a[maxn+10][maxn+10],fac[maxn+10]={1},inv[maxn+10];
long long sumn;
vector<int>va[maxn+10];
long long rd()
{
	bool bz=false;
	char ch=getchar();
	long long ans=0;
	while(!isdigit(ch))
	{
		if(ch=='-')
			bz=true;
		ch=getchar();
	}
	while(isdigit(ch))
	{
		ans=(ans<<3)+(ans<<1)+ch-'0';
		ch=getchar();
	}
	if(bz)
		return -ans;
	return ans;
}
void wrt(long long x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x<=9)
		putchar(x+'0');
	else
	{
		wrt(x/10);
		putchar(x%10+'0');
	}
	return;
}
void ad(int x,int y)
{
	e[cnt].t=y;
	e[cnt].nxt=fst[x];
	fst[x]=cnt++;
	return;
}
long long pw(long long x,long long y)
{
	long long ans=1,b=y,f=x;
	while(b)
	{
		if(b&1)
			ans=ans*f%md;
		f=f*f%md;
		b>>=1;
	}
	return ans;
}
void dfsa(int x,int y)
{
	int i,suma=0;
	long long summ=1;
	if(y==va[x].size())
	{
		for(i=0;i<=va[x].size()-1;++i)
		{
			summ=summ*a[va[x][i]][b[i]]%md;
			suma+=b[i];
		}
		for(i=0;i<=va[x].size()-1;++i)
		{
			sumn=(sumn-summ*fac[suma-1]%md*inv[suma]%md*b[i]%md*sz[va[x][i]]%md+md)%md;
			a[x][b[i]+1]=(a[x][b[i]+1]+summ*fac[suma-1]%md*inv[suma]%md*b[i]%md)%md;
		}
		return;
	}
	for(i=1;i<=sz[va[x][y]];++i)
	{
		if(a[va[x][y]][i])
		{
			b[y]=i;
			dfsa(x,y+1);
		}
	}
	return;
}
void dfs(int x)
{
	int i,y;
	bz[x]=false;
	sz[x]=1;
	va[x].clear();
	for(i=1;i<=n;++i)
		a[x][i]=0;
	for(i=fst[x];~i;i=e[i].nxt)
	{
		if(bz[y=e[i].t])
		{
			dfs(y);
			sz[x]+=sz[y];
			sumn+=sz[y];
			va[x].push_back(y);
		}
	}
	if(!va[x].size())
	{
		a[x][1]=1;
		return;
	}
	dfsa(x,0);
	return;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int i;
	c=rd();
	t=rd();
	for(i=1;i<=maxn;++i)
		fac[i]=fac[i-1]*i%md;
	inv[maxn]=pw(fac[maxn],md-2);
	for(i=maxn-1;i>=0;--i)
		inv[i]=inv[i+1]*(i+1)%md;
	while(t--)
	{
		n=rd();
		for(i=1;i<=n;++i)
			fst[i]=-1;
		cnt=0;
		for(i=1;i<=n-1;++i)
		{
			u=rd();
			v=rd();
			ad(u,v);
			ad(v,u);
		}
		for(i=1;i<=n;++i)
			bz[i]=true;
		sumn=0;
		dfs(1);
		printf("%lld\n",sumn);
	}
	return 0;
}
