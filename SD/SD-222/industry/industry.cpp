#include<bits/stdc++.h>
using namespace std;
int c,n,m,rt,f[100005][20],dep[100005];
vector<int>g[100005];
struct node
{
	int n,c[12];
	bool operator<(const node &p)const
	{
		for(int i=1;i<=max(n,p.n);i++)
		{
			if(c[i]<p.c[i])return 0;
			if(c[i]>p.c[i])return 1;
		}
		return 0;
	}
}dat[12];
void solve1()
{
	for(int i=1;i<=n;i++)if(g[i].size()>1)rt=i;
	cin>>m;
	for(int i=1,s,t,o,r,z;i<=m;i++)
	{
		cin>>s>>t>>o>>z>>r;
		if(s==t)cout<<"1\n";
		else if(s==rt||t==rt)
		{
			if(o&&z)cout<<2+2*(r>1)<<'\n';
			else if(o||z)cout<<1+(r>1)<<'\n';
			else cout<<(r>1)<<'\n';
		}
		else
		{
			if(o&&z)cout<<3+4*(r>1)+2*(r>2)<<'\n';
			else if(o||z)cout<<1+(r>1)+(r>2)<<'\n';
			else cout<<(r>2)<<'\n';
		}
	}
}
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1;f[u][0]=fa;
	for(int i=1;i<20;i++)f[u][i]=f[f[u][i-1]][i-1];
	for(int v:g[u])if(v!=fa)dfs(v,u);
}
int lca(int u,int v)
{
	for(int i=19;~i;i--)if(dep[f[u][i]]>=dep[v])u=f[u][i];
	for(int i=19;~i;i--)if(dep[f[v][i]]>=dep[u])v=f[v][i];
	if(u==v)return u;
	for(int i=19;~i;i--)if(f[u][i]!=f[v][i]){u=f[u][i];v=f[v][i];}
	return f[u][0];
}
void solve2()
{
	dfs(1,0);cin>>m;
	for(int i=1,s,t,o,r,z,p;i<=m;i++)
	{
		cin>>s>>t>>o>>z>>r;p=lca(s,t);
		if(o&&z)cout<<dep[s]+dep[t]-dep[p]<<'\n';
		else if(o||z)cout<<"1\n";
		else cout<<(s==t)<<'\n';
	}
}
void getprss(int u,int fa)
{
	memset(dat[u].c,0,sizeof(dat[u].c));
	int sz=1,ct=0;
	node tmp[12];
	for(int v:g[u])if(v!=fa)
	{
		getprss(v,u);
		tmp[++ct]=dat[v];
	}
	sort(tmp+1,tmp+ct+1);dat[u].c[1]=1;
	for(int i=1;i<=ct;i++)for(int j=1;j<=tmp[i].n;j++)dat[u].c[++sz]=tmp[i].c[j]+1;
	dat[u].n=sz;
}
void solve3()
{
	cin>>m;
	for(int i=1,s,t,o,r,z,rk;i<=m;i++)
	{
		cin>>s>>t>>o>>z>>r;
		rk=1;getprss(s,0);
		for(int j=1;j<=n;j++)if(dat[j]<dat[t])rk++;
		cout<<(rk<=r)<<'\n';
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++)
	{
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(c==1)solve1();
	else if(c==2)solve2();
	else solve3();
}
/*
我是 @adorablE_buttErfly ，我已急哭。
我草，D2T1>D1总分也太搞笑了。 
8:25 下发文件，怎么有交互题？？？还是两道？还是 T1 T2？没救了。
8:44 现在我 T1 有一个 >42.36 分的算法，事实上要更高，因为卡不满。
8:51 好的现在我有一个 >48.46 分的算法。
9:11 好的现在我有一个 >72.05 分的做法，也就是 2n+logn 再拼上 A 性质和 B 性质的 n+logn。
10:01 好的现在我写完了 T1 的 >72.05 分。
10:26 感觉 T2 会 0pts 啊，先去看看 T3。
10:35 那我 T3 怎么只会 16，生气了。两天都没上 100 也太搞笑了。 
11:13 等等这个 T3 一秒让我想到最长待机啊，不过涉及到的序数要大一点到 e0。
11:14 我草这个东西是不是叫 KP Hydra 来着！一秒转成 PrSS。
11:43 没用吧仍然过不了 7~8。
12:04 算了先把 16 写了，我赌正解绝对和 ggg 有关。
13:08 写完了，观察 T2。 
*/
