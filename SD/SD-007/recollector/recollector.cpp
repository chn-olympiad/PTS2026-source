#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e3+10,Mod=998244353;
inline ll qpow(ll a,ll b=Mod-2)
{
	ll ans=1;
	while(b)
	{
		if(b&1) (ans*=a)%=Mod;
		(a*=a)%=Mod;b>>=1;
	}
	return ans;
}
int n,f[N][N],zb[N][N],p[N][N],tmp;
vector<int> vc[N];
set<int> S[N];
int now,ban1,ban2,len;
void dfs1(int stp,int sum,int P)//分母为sum,概率为P 
{
	if(stp>=(int)vc[now].size()) return (tmp+=1LL*len*qpow(sum)%Mod*P%Mod)%=Mod,void();
	if(vc[now][stp]==ban1||vc[now][stp]==ban2) return dfs1(stp+1,sum,P),void();
	int v=vc[now][stp];
	for(int j:S[v]) dfs1(stp+1,sum+j,1LL*P*f[v][j]%Mod);
}
void dfs(int u,int fa)
{
	if(fa&&(int)vc[u].size()==1) return f[u][1]=1,S[u].insert(1),void();
	for(int v:vc[u])
	{
		if(v==fa) continue;
		dfs(v,u);
	}
	ban1=fa;now=u;
	for(int v:vc[u])
	{
		if(v==fa) continue;
		ban2=v;
		for(int j:S[v])
		{
			tmp=0;//tmp=f[u][j+1]
			len=j;
			dfs1(0,len,f[v][j]);
			(zb[u][v]+=tmp)%=Mod;
			(f[u][j+1]+=tmp)%=Mod;
		}
	}
	for(int j=0;j<n;j++)
		if(f[u][j]) S[u].insert(j);
}
int ans;
void dfs2(int u,int fa)
{
	for(int j=1;j<n;j++) (ans+=1LL*j*p[u][j]%Mod)%=Mod;
	for(int v:vc[u])
	{
		if(v==fa) continue;
		for(int j=0;j<n;j++)
		{
			(p[v][j]+=1LL*p[u][j]*zb[u][v]%Mod)%=Mod;
			(p[v][j+1]+=1LL*p[u][j]*(1-zb[u][v]+Mod)%Mod)%=Mod;
		}
		dfs2(v,u);
	}
}
void solve()
{
	ans=0;
	for(int i=1;i<=n;i++)
	{
		for(int j=0;j<n;j++) p[i][j]=0;
		for(int j:S[i]) f[i][j]=0;
		S[i].clear();
		for(int j:vc[i]) zb[i][j]=0;
		vc[i].clear();
	}
	p[1][0]=1;
	scanf("%d",&n);
	for(int i=1;i<=n;i++) vc[i].clear(),S[i].clear();
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) f[i][j]=0;
	for(int i=1,u,v;i<n;i++)
	{
		scanf("%d%d",&u,&v);
		vc[u].push_back(v);
		vc[v].push_back(u);
	}
	dfs(1,0);
	dfs2(1,0);
	printf("%d\n",ans);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;scanf("%d%d",&c,&T);
	while(T--) solve();
	return 0;
}





/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/













/*
超意兴好吃
开场观察了一下都不可做。
看下T1部分分，首先有个链全输出0。 
想一下T1做法，可以设p[u][i]表示节点u，从u到1的轻边数为i的概率，
p[1][0]=1，然后考虑从上到下递推，考虑从u转移到他的儿子要考虑u->v是轻/重边的概率。
所以问题转化成了求每条边是轻重边的概率。
所以直接枚举一个点子树里面所有边是轻/重边就可以做前5个点了。
然后是不是考虑设计f[u][i]表示点u，重链长i的概率，然后对于每个u只需要考虑他的儿子们而不需要考虑子树中的所有点。
额这样的话每次计算就要枚举所有边并枚举每个儿子的重链长度。复杂度O(?)，不管了先实现一下。
recollector6跑了0.4s，recollector7跑了9.3s，直接随一颗大小1500的树都要20s，***什么水样例 
额不会了，现在得分是28+0+0，先看后边的吧。  
*/

//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
//freopen("recollector.in","r",stdin);
//freopen("recollector.out","w",stdout);
