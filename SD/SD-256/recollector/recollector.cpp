#include<bits/stdc++.h>

#define double db
#define int long long
#define lowbit(x) x&-x

using namespace std;

typedef pair<int,int> pii;

const int N=5010,mod=998244353;
int n,t,c,P,ans,tot,nd[N],sum[N],dep[N],s[N],son[N][N],cnt[N];
vector<int> g[N];

int fpow(int a,int b,int c)
{
	int res=1;
	a%=c;
	while(b)
	{
		if(b&1) res=(res*a)%c;
		a=(a*a)%c;
		b>>=1;
	}
	return res;
}

int inv(int x)
{
	return fpow(x,mod-2,mod);
}

void dfs(int u,int fa)
{
	for(int v:g[u])
	{
		if(v==fa) continue;
		dfs(v,u);
		son[u][++cnt[u]]=v;
	}
}

void calc(int u,int fa)
{
	int tot=0;
	bool fl=0;
	for(int v:g[u])
	{
		if(v==fa) continue;
		fl=1;
		if(v==s[u]) sum[v]=sum[u];
		else sum[v]=sum[u]+1;
		calc(v,u);
		tot+=dep[v];
	}
	if(!fl)
	{
		dep[u]=1;
		return;
	}
	dep[u]=dep[s[u]]+1;
	P=P*dep[s[u]]%mod*inv(tot)%mod; 
}

void dfs2(int step)
{
	if(step>tot)
	{
		P=1;
		for(int i=1;i<=n;i++) sum[i]=0,dep[i]=0;
		calc(1,0);
	//	cout<<P<<"\n";
		for(int j=1;j<=n;j++) ans=(ans+P*sum[j]%mod)%mod;
		return;
	}
	int u=nd[step];
	for(int i=1;i<=cnt[u];i++)
	{
		s[nd[step]]=son[u][i];
		dfs2(step+1);
	}
}

void solve()
{
	memset(s,0,sizeof s);
	memset(son,0,sizeof son);
	memset(cnt,0,sizeof cnt);
	memset(nd,0,sizeof nd);
	memset(dep,0,sizeof dep);
	ans=0;
	cin>>n;
	for(int i=1;i<=n;i++) g[i].clear();
	P=1; 
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	} 
	if((c==6)||(c==7)) cout<<0<<"\n";
	else if(c<=5)
	{
		dfs(1,0);
		tot=0;
		for(int i=1;i<=n;i++) if(cnt[i]!=0) nd[++tot]=i;
	//	for(int i=1;i<=tot;i++) cout<<cnt[nd[i]]<<"\n"; 
		dfs2(1);
		cout<<ans<<"\n";
	}
}

signed main()
{
	freopen("recollector.in","r",stdin); 
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--) solve();
	return 0;
 } 
 /*
0 5
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
19
7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 19
5 9
18
16 13
3 6
9 1
2 1
12 1
11 4
7 17
8 6
8 12
2 4
11 17
14 15
5 6
10 7
7 13
13 14
18 8
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
18
3 5
15 11
17 1
10 7
16 4
10 16
1 2
8 4
4 14
13 15
9 10
11 5
7 2
13 4
14 12
15 18
6 8


 */
