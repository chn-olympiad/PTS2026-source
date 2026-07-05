#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
#define mp make_pair
#define pb emplace_back
#define sz(v) (int)((v).size())
#define ALL(v) (v).begin(),(v).end()
#define rALL(v) (v).rbegin(),(v).rend()
#define srt(v) sort(ALL(v))
#define rsrt(v) sort(rALL(v))
#define uni(v) (v).resize(unique(ALL(v))-(v).begin())
#define lb(v,x) (int)(lower_bound(ALL(v),(x))-(v).begin())
#define ub(v,x) (int)(upper_bound(ALL(v),(x))-(v).begin())
#define inf 0x3f3f3f3f
using ll=long long;
using ull=unsigned long long;
using i128=__int128_t;
using pii=pair<int,int>;
using pll=pair<ll,ll>;
using ld=long double;
using db=double;
mt19937_64 rng(114514);
void init(int c,int t){}
bitset<512> E[512];
inline int count_e(int n)
{
	int ret=0;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			ret+=E[i][j];
	return ret;
}
void dfs_euler(int u,int n,vector<int> &res)
{
	int p=1;
	while(p<=n)
	{
		while(p<=n&&!E[u][p]) p++;
		if(p>n) break;
		E[u][p]=E[p][u]=0;
		dfs_euler(p,n,res);
	}
	res.pb(u);
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	for(int i=0;i<512;i++) E[i]=0;
	if(k==2)
	{
		report(n*(n-1)/2);
		for(int i=0;i<m;i++)
		{
			E[u[i]][v[i]].flip();
			E[v[i]][u[i]].flip();
		}
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(!E[i][j])
					invert({i,j});
		return ;
	}
	int d_parity=0;
	int m_parity=0;
	if((k-1)%2) d_parity=1;
	if(k*(k-1)/2%2) m_parity=1;
	if(d_parity&&m_parity)
	{
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++) if(i!=j)
				E[i][j]=1;
	}
	else if(d_parity)
	{
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++) if(i!=j)
				E[i][j]=1;
		if((n*(n-1)/2-m)%2)
			E[1][2]=E[2][1]=0;
	}
	else if(m_parity)
	{
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++) if(i!=j)
				E[i][j]=1;
		vector<int> deg(n+1);
		for(int i=0;i<m;i++)
		{
			deg[u[i]]^=1;
			deg[v[i]]^=1;
		}
		vector<int> pl;
		for(int i=1;i<=n;i++)
			if(deg[i]!=(n-1)%2)
				pl.pb(i);
		assert(sz(pl)%2==0);
		for(int i=0;i<sz(pl);i+=2)
			E[pl[i]][pl[i+1]]=E[pl[i+1]][pl[i]]=0;
	}
	else
	{
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++) if(i!=j)
				E[i][j]=1;
		vector<int> deg(n+1);
		for(int i=0;i<m;i++)
		{
			deg[u[i]]^=1;
			deg[v[i]]^=1;
		}
		vector<int> pl;
		for(int i=1;i<=n;i++)
			if(deg[i]!=(n-1)%2)
				pl.pb(i);
		assert(sz(pl)%2==0);
		for(int i=0;i<sz(pl);i+=2)
			E[pl[i]][pl[i+1]]=E[pl[i+1]][pl[i]]=0;
		if((count_e(n)-m)%2)
		{
			if(sz(pl))
			{
				int p=1;
				while(p==pl[0]||p==pl[1]) p++;
				E[pl[0]][p]=E[p][pl[0]]=0;
				E[pl[1]][p]=E[p][pl[1]]=0;
				E[pl[0]][pl[1]]=E[pl[1]][pl[0]]=1;
			}
			else
			{
				for(int i=1;i<=3;i++)
					for(int j=1;j<=3;j++) if(i!=j)
						E[i][j]=0;
			}
		}
	}
	report(count_e(n));
	for(int i=0;i<m;i++)
	{
		E[u[i]][v[i]].flip();
		E[v[i]][u[i]].flip();
	}
	for(int i=0;i<n*(n-1)/(k*(k-1));i++)
	{
		vector<int> vec;
		for(int j=1;j<=n;j++) vec.pb(j);
		shuffle(ALL(vec),rng);
		vec.resize(k);
		invert(vec);
		for(auto x:vec)
			for(auto y:vec)
				if(x!=y)
					E[x][y].flip();
	}
	vector<int> bad_d;
	auto change_d=[&](int a,int b)
	{
		vector<int> vec;
		for(int i=1;i<=n;i++)
			if(i!=a&&i!=b)
			{
				vec.pb(i);
				if(sz(vec)==k-1) break;
			}
		assert(sz(vec)==k-1);
		vec.pb(a);
		invert(vec);
		vec.pop_back();
		vec.pb(b);
		invert(vec);
		vec.pop_back();
		for(auto x:vec)
		{
			E[a][x].flip();
			E[x][a].flip();
			E[b][x].flip();
			E[x][b].flip();
		}
	};
	if(count_e(n)%2)
	{
		assert(m_parity);
		vector<int> vec;
		for(int i=1;i<=k;i++) vec.pb(i);
		invert(vec);
		for(int i=1;i<=k;i++)
			for(int j=i+1;j<=k;j++)
			{
				E[i][j].flip();
				E[j][i].flip();
			}
	}
	for(int i=1;i<=n;i++)
		if(E[i].count()%2)
			bad_d.pb(i);
	if(sz(bad_d))
	{
		assert(d_parity);
		assert(sz(bad_d)%2==0);
		for(int i=0;i<sz(bad_d);i+=2)
		{
			int a=bad_d[i];
			int b=bad_d[i+1];
			change_d(a,b);
		}
	}
	vector<int> fa(n+1);
	auto anc=[&](int x)
	{
		while(fa[x]!=x) x=fa[x]=fa[fa[x]];
		return x;
	};
	vector<pii> rep(n+1);
	vector<int> cnt(n+1);
	for(int i=1;i<=n;i++)
		fa[i]=i;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			if(E[i][j])
				fa[anc(i)]=anc(j);
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			if(E[i][j])
			{
				cnt[anc(i)]++;
				rep[anc(i)]=pii(i,j);
			}
	vector<int> odd;
	for(int i=1;i<=n;i++)
		if(fa[i]==i)
			if(cnt[i]%2)
				odd.pb(i);
	assert(sz(odd)%2==0);
	auto connect4=[&](int a,int b,int c,int d)
	{
		if(a==c||b==d) return ;
		assert(a!=b&&b!=c&&c!=d&&d!=a);
		vector<int> nds={a,b,c,d};
		vector<int> oth;
		if(k>2)
			for(int i=1;i<=n;i++)
				if(i!=a&&i!=b&&i!=c&&i!=d)
				{
					oth.pb(i);
					if(sz(oth)==k-2) break;
				}
		assert(sz(oth)==k-2);
		for(int i=0;i<4;i++)
		{
			int j=(i+1)%4;
			E[nds[i]][nds[j]].flip();
			E[nds[j]][nds[i]].flip();
			oth.pb(nds[i]);
			oth.pb(nds[j]);
			invert(oth);
			oth.pop_back();
			oth.pop_back();
		}
	};
	auto connect_alot=[&](vector<int> nds)
	{
		vector<int> oth;
		if(k>2)
			for(int i=1;i<=n;i++)
			{
				int ok=1;
				for(auto x:nds) if(i==x)
				{
					ok=0;
					break;
				}
				if(ok)
				{
					oth.pb(i);
					if(sz(oth)==k-2) break;
				}
			}
		assert(sz(oth)==k-2);
		for(int i=0;i<sz(nds);i++)
		{
			int j=(i+1)%sz(nds);
			E[nds[i]][nds[j]].flip();
			E[nds[j]][nds[i]].flip();
			oth.pb(nds[i]);
			oth.pb(nds[j]);
			invert(oth);
			oth.pop_back();
			oth.pop_back();
		}
	};
	for(int i=0;i<sz(odd);i+=2)
	{
		int a=odd[i];
		int b=odd[i+1];
		pii Ea=rep[a];
		pii Eb=rep[b];
		fa[a]=b;
		connect4(Ea.first,Ea.second,Eb.first,Eb.second);
	}
	for(int i=1;i<=n;i++)
		if(fa[i]==i)
		{
			vector<int> euler;
			dfs_euler(i,n,euler);
			while(sz(euler)>2)
			{
				int s=sz(euler);
				if(euler[s-1]==euler[s-3])
				{
					euler.pop_back();
					euler.pop_back();
					continue;
				}
				int lim=n-k+2;
				int len=min(s-1,lim/2*2);
				if(euler[s-1]==euler[s-len])
				{
					int tmp=euler.back();
					vector<int> vec;
					for(int j=0;j<len;j++)
					{
						vec.pb(euler.back());
						euler.pop_back();
					}
					vec.pop_back();
					int tmp2=vec.back();
					vec.pb(euler.back());
					euler.pb(tmp2);
					euler.pb(tmp);
					connect_alot(vec);
				}
				else
				{
					int tmp=euler.back();
					vector<int> vec;
					for(int j=0;j<len-1;j++)
					{
						vec.pb(euler.back());
						euler.pop_back();
					}
					vec.pb(euler.back());
					euler.pb(tmp);
					connect_alot(vec);
				}
			}
			assert(sz(euler)==1);
		}
}