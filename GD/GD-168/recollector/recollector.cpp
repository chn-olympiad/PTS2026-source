#include<stdio.h>
const int mod=998244353;
int fir[5005],num,a,b,n,opid,t;
struct ss{int ed,nxt;}bia[10005];
int siz[5005],zl[5005],son[5005],fas[5005];
long long ans,gl;bool ff;
int max(int a,int b){return a>b?a:b;}
long long ksm(long long a,long long b)
{
	if(b==0) return 1;
	if(b==1) return a;
	long long rt=ksm(a,b/2);
	return rt*rt%mod*(b&1?a:1)%mod;
}
void init()
{
	for(int i=1;i<=n;i++)
	fir[i]=siz[i]=son[i]=fas[i]=0;
	for(int i=1;i<=num;i++)
	bia[i].ed=bia[i].nxt=0;
	num=ans=0;ff=1;
}
void dfs(int wh,int fa)
{
	fas[wh]=fa;
	for(int i=fir[wh];i;i=bia[i].nxt)
	if(bia[i].ed!=fa)
	{
		dfs(bia[i].ed,wh);
		siz[wh]+=siz[bia[i].ed];
	}siz[wh]++;
}
void cal(int wh,int fa)
{
	if(siz[wh]==1){zl[wh]=1;return;}
	long long sum=0;
	for(int i=fir[wh];i;i=bia[i].nxt)
	if(bia[i].ed!=fa)
	cal(bia[i].ed,wh);
	for(int i=fir[wh];i;i=bia[i].nxt)
	if(bia[i].ed!=fa)
	sum+=zl[bia[i].ed];
	gl*=(zl[son[wh]]*ksm
	(sum,mod-2)%mod+mod)%mod,gl%=mod;
	zl[wh]=zl[son[wh]]+1;
}
void solve(int wh)
{
	if(wh>n)
	{
		gl=1,cal(1,0);for(int i=1;i<=n;i++)
		for(int j=fir[i];j;j=bia[j].nxt)
		if(bia[j].ed!=fas[i]&&bia[j].ed!=son[i])
		ans+=gl*siz[bia[j].ed]%mod,ans%=mod;
		return;
	}
	if(siz[wh]==1){solve(wh+1);return;}
	for(int i=fir[wh];i;i=bia[i].nxt)
	if(bia[i].ed!=fas[wh])
	son[wh]=bia[i].ed,solve(wh+1);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&opid,&t);while(t--)
	{
		scanf("%d",&n),init();
		for(int i=1;i<n;i++)
		scanf("%d%d",&a,&b),ff&=(a==i&&b==i+1),
		bia[++num].ed=b,bia[num].nxt=fir[a],fir[a]=num,
		bia[++num].ed=a,bia[num].nxt=fir[b],fir[b]=num;
		if(ff){putchar('0'),putchar('\n');continue;}
		dfs(1,0),solve(1),printf("%lld\n",ans);
	}
}
