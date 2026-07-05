#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5,mod=998244353;
int c,t,n,dep[N],siz[N],f[N],l[N],son[N],tp[N];
vector<int> g[N];
struct fs{int fz,fm;}x[N],ans[N];
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1,siz[u]=1,f[u]=fa;
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		if(siz[v]>siz[son[u]]) son[u]=v;
	}
}
void dfs1(int u,int fa,int top)
{
	tp[u]=top;
	if(son[u]) dfs1(son[u],u,tp[u]);
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa||v==son[u]) continue;
		dfs1(v,u,v);
	}
}
void dfs2(int u,int fa)
{
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa) continue;
		dfs2(v,u);
	}
	int sum=0;
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa) continue;
		sum+=l[v];
	}
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v==fa) continue;
		int fz=l[v],fm=sum;
		int d=__gcd(fz,fm);
		fz/=d,fm/=d;
		x[v]={fz,fm}; 
	}
}
int lj[N],bird[N],qb[N];
bool bj[N];
bool cmp(int x,int y){return dep[x]<dep[y];}
int lcm(int x,int y){return x*y/__gcd(x,y);}
void solve(int u)
{
	int top=0,now=u;
	while(1)
	{
		if(now==1) break;
		lj[++top]=now;
		now=f[now];
	}
	for(int i=1;i<=top/2;i++) swap(lj[i],lj[top-i+1]);
	for(int i=0;i<(1<<top);i++)
	{
		int cnt=top;
		for(int j=1;j<=top;j++) bj[j]=0;
		for(int j=0;j<top;j++)
			if((i>>j)&1) cnt--,bj[j+1]=1;
		fs num={1,1};
		for(int j=1;j<=top;j++)
		{
			if(bj[j])
			{
				num.fz*=x[lj[j]].fz,num.fm*=x[lj[j]].fm;
				int d=__gcd(num.fz,num.fm);
				num.fz/=d,num.fm/=d;
			}
			else
			{
				int fa=f[lj[j]];
				fs he={0,1};
				for(int k=0;k<g[fa].size();k++)
				{
					int v=g[fa][k];
					if(v==f[fa]||v==lj[j]) continue;
					int l=lcm(x[v].fm,he.fm);
					int s1=l/x[v].fm,s2=l/he.fm;
					he.fz*=s2,he.fm*=s2;
					he.fz+=x[v].fz*s1;
					int d=__gcd(he.fz,he.fm);
					he.fz/=d,he.fm/=d;
				}
				num.fz*=he.fz,num.fm*=he.fm;
				int d=__gcd(num.fz,num.fm);
				num.fz/=d,num.fm/=d;
			}
		}
		num.fz*=cnt;
		int d=__gcd(num.fz,num.fm);
		num.fz/=d,num.fm/=d;
		int l=lcm(num.fm,ans[u].fm); 
		int s1=l/num.fm,s2=l/ans[u].fm;
		ans[u].fm=l,ans[u].fz*=s2;
		ans[u].fz+=num.fz*s1;
		d=__gcd(ans[u].fz,ans[u].fm);
		ans[u].fz/=d,ans[u].fm/=d;
	}
}
int ksm(int a,int b)
{
	int ans=1;
	while(b)
	{
		if(b&1) ans=1ll*ans*a%mod;
		a=1ll*a*a%mod;
		b>>=1; 
	}
	return ans;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		for(int i=1;i<=n;i++) 
		{
			g[i].clear();
			ans[i]={0,1},x[i]={0,0},dep[i]=siz[i]=f[i]=l[i]=son[i]=tp[i]=0;
		}
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		dfs1(1,0,1);
		for(int i=1;i<=n;i++)
		{
			int now=i;
			l[i]=1;
			while(1)
			{
				if(g[now].size()==1&&g[now][0]==f[now]) break;
				now=son[now];
				l[i]++;
			}
		}
		dfs2(1,0);
		for(int i=1;i<=n;i++) bird[i]=i;
		sort(bird+1,bird+1+n,cmp);
		for(int i=2;i<=n;i++)
		{
			int u=bird[i];
			solve(u);
		}
		fs tot={0,1};
		for(int i=2;i<=n;i++)
		{
			int l=lcm(tot.fm,ans[i].fm); 
			int s1=l/tot.fm,s2=l/ans[i].fm;
			tot.fm=l,tot.fz*=s1;
			tot.fz+=ans[i].fz*s2;
			int d=__gcd(tot.fz,tot.fm);
			tot.fz/=d,tot.fm/=d;
		} 
		cout<<1ll*tot.fz*ksm(tot.fm,mod-2)%mod<<endl;
	}
	return 0;
} 
