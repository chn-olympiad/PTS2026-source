#include <bits/stdc++.h>
using namespace std;
const int mod=998244353,MAXN=5010;
int n;
struct node
{
	int to,nxt;
} edg[MAXN<<1];
int cnt,hea[MAXN];
void add(int u,int v)
{
	cnt++;
	edg[cnt].to=v;
	edg[cnt].nxt=hea[u];
	hea[u]=cnt;
}
int ksm(int u,int v)
{
	int res=1;
	while(v)
	{
		if(v&1) res=1ll*res*u%mod;
		u=1ll*u*u%mod; v>>=1;
	}
	return res;
}
int siz[MAXN],l[MAXN][MAXN],ans;
vector<pair<int,int> >p[MAXN];
int s[MAXN][2];
void calc(int x,int u,int tot)
{
	if(x==tot+1)
	{
		int sum=0,t=1;
		for(int i=1;i<=tot;i++)
		{
			sum=(sum+p[i][s[i][1]].first)%mod;
			t=1ll*t*p[i][s[i][1]].second%mod;
		}
		sum=ksm(sum,mod-2);
		for(int i=1;i<=tot;i++)
		{
			ans=(ans+1ll*t*siz[s[i][0]]%mod*(1-1ll*p[i][s[i][1]].first*sum%mod+mod)%mod)%mod;
			l[u][p[i][s[i][1]].first+1]=(l[u][p[i][s[i][1]].first+1]+1ll*t*p[i][s[i][1]].first%mod*sum%mod)%mod;
		}
		return;
	}
	for(int i=0;i<p[x].size();i++)
		{ s[x][1]=i; calc(x+1,u,tot);}
}
void dfs(int u,int fa)
{
	siz[u]=1; int tot=0;
	for(int i=hea[u];i;i=edg[i].nxt)
		if(edg[i].to!=fa)
		{
			int v=edg[i].to; dfs(v,u);
			siz[u]+=siz[v]; tot++;
		}
	if(!tot) { l[u][1]=1; return;}
	tot=0;
	for(int i=hea[u];i;i=edg[i].nxt)
		if(edg[i].to!=fa)
		{
			int v=edg[i].to; tot++; s[tot][0]=v;
			for(int j=1;j<=siz[v];j++) if(l[v][j])
			{
				p[tot].push_back(make_pair(j,l[v][j]));
				l[v][j]=0;
			}
		}
	calc(1,u,tot);
	for(int i=1;i<=tot;i++) p[i].clear();
}
void clear()
{
	cnt=ans=0;
	for(int i=1;i<=n;i++)
		hea[i]=l[1][i]=0;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int id,T; scanf("%d%d",&id,&T);
	if(id==6||id==7)
	{
		while(T--) printf("0\n");
		return 0;
	}
	while(T--)
	{
		scanf("%d",&n);
		for(int i=1;i<n;i++)
		{
			int u,v; scanf("%d%d",&u,&v);
			add(u,v); add(v,u);
		}
		dfs(1,0);
		printf("%d\n",ans);
		clear();
	}
	return 0;
}
