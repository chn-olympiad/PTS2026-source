//152+138=290
//´«Ææ138 
#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define mp make_pair
#define vii vector<int>
#define pb push_back
#define ppb pop_back
#define vpi vector<pii>
#define fi first
#define sec second
#define qii queue<int>
using namespace std;
const int N=2e5+5;
int head[N],nex[N],to[N],tot;
int deg[N];
int n,q,c;
void add_edge(int x,int y){tot++,nex[tot]=head[x],head[x]=tot,to[tot]=y;}
namespace SUB1
{
	void solve()
	{
		int p=0;
		for(int i=1;i<=n;i++)if(deg[i]==n-1)p=i;
		int CNT=0;
		while(q--)
		{
			int s,t,o1,o2,r,ans=0;
			scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
			CNT++;
			if(CNT==17)
			{
				CNT++;
				CNT--;
			}
			vii inc1,inc2;
			if(!o1)inc1.pb(s);
			else
			{
				if(s==t)inc1.pb(s);
				else if(s==p||t==p)inc1.pb(s),inc1.pb(t);
				else inc1.pb(s),inc1.pb(t),inc1.pb(p);
			}
			if(!o2)inc2.pb(t);
			else
			{
				if(s==t)inc2.pb(s);
				else if(s==p||t==p)inc2.pb(s),inc2.pb(t);
				else inc2.pb(s),inc2.pb(t),inc2.pb(p);
			}
			for(int i:inc1)
			{
				for(int j:inc2)
				{
					int R=0;
					if(i==p)
					{
						if(j==p)R=1;
						else R=2;
					}
					else
					{
						if(j==i)R=1;
						else if(j==p)R=2;
						else R=3;
					}
					ans+=(R<=r);
				}
			}
			printf("%d\n",ans);
		}
	}
}
int siz[N],son[N],top[N],dep[N],fa[N];
void dfs1(int x,int f)
{
	siz[x]=1,dep[x]=dep[f]+1,fa[x]=f;
	for(int i=head[x];i;i=nex[i])
	{
		int y=to[i];
		if(y!=f)
		{
			dfs1(y,x),siz[x]+=siz[y];
			if(siz[son[x]]<siz[y])son[x]=y;
		}
	}
}
void dfs2(int x,int tp)
{
	top[x]=tp;
	if(!son[x])return ;
	dfs2(son[x],tp);
	for(int i=head[x];i;i=nex[i])
	{
		int y=to[i];
		if(y!=fa[x]&&y!=son[x])dfs2(y,y);
	}
}
int lca(int x,int y)
{
	while(top[x]!=top[y])
	{
		if(dep[top[x]]>dep[top[y]])x=fa[top[x]];
		else y=fa[top[y]];
	}
	if(dep[x]<dep[y])return x;
	return y;
}
int dis(int x,int y){return dep[x]+dep[y]-2*dep[lca(x,y)];}
int ans[N];
struct Q{int y,r,num;};
vector<Q>ask[N];
int Dep[N],a[N],s[N];
vii S[N];
int RK[N];
void dfs(int x,int f)
{
	Dep[x]=0,S[x].clear();
	for(int i=head[x];i;i=nex[i])
	{
		int y=to[i];
		if(y!=f)dfs(y,x),Dep[x]=max(Dep[x],Dep[y]+1),S[x].pb(y);
	}
}
bool cmp(int x,int y)
{
	int s=(int)min(S[x].size(),S[y].size())-1;
	for(int i=0;i<=s;i++)if(RK[S[x][i]]!=RK[S[y][i]])return RK[S[x][i]]<RK[S[y][i]];
	if(S[x].size()!=S[y].size())return S[x].size()<S[y].size();
	return x<y;
}
bool eq(int x,int y)
{
	int s=(int)min(S[x].size(),S[y].size())-1;
	for(int i=0;i<=s;i++)if(RK[S[x][i]]!=RK[S[y][i]])return 0;
	if(S[x].size()!=S[y].size())return 0;
	return 1;
}
int main()
{
//	return system("fc industry.out industry.ans");
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1,x,y;i<n;i++)scanf("%d%d",&x,&y),add_edge(x,y),add_edge(y,x),deg[x]++,deg[y]++;
	scanf("%d",&q),dfs1(1,0),dfs2(1,1);
	int bz=0;
	for(int i=1;i<=n;i++)bz|=(deg[i]==n-1);
	if(bz)return SUB1::solve(),0;
	for(int i=1;i<=q;i++)
	{
		int s,t,o1,o2,r;
		scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
		if(r==1)
		{
			if(o1==0&&o2==0)ans[i]=(s==t);
			else if(o1==0||o2==0)ans[i]=1;
			else ans[i]=dis(s,t)+1;
			continue;
		}
		ask[s].pb((Q){t,r,i});
	}
	for(int i=1;i<=n;i++)
	{
		if(ask[i].empty())continue;
		dfs(i,0);
		for(int j=1;j<=n;j++)a[j]=j;
		sort(a+1,a+1+n,[](int x,int y){return Dep[x]<Dep[y];});
		int rk=0;
		for(int j=1;j<=n;j++)
		{
			int las=j;
			vii now;
			while(j<n&&Dep[a[j+1]]==Dep[a[j]])j++;
			for(int k=las;k<=j;k++)now.pb(a[k]),sort(S[a[k]].begin(),S[a[k]].end(),[](int x,int y){return RK[x]>RK[y];});
			sort(now.begin(),now.end(),cmp);
			int S=(int)now.size()-1;
			for(int i=0;i<=S;i++)
			{
				int las=i;
				while(i<S&&eq(now[i],now[i+1]))i++;
				rk++;
				for(int j=las;j<=i;j++)RK[now[j]]=rk;
			}
		}
		for(int i=1;i<=n;i++)s[i]=0;
		for(int i=1;i<=n;i++)s[RK[i]]++;
		for(int i=n;i>=1;i--)s[i]+=s[i+1];
		for(Q j:ask[i])ans[j.num]=(s[RK[j.y]+1]+1<=j.r);
	}
	for(int i=1;i<=q;i++)printf("%d\n",ans[i]);
}
