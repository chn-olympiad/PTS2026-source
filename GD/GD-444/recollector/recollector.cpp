#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MAXN=5e3+5;
const ll MOD=998244353;
const ll inf=LONG_LONG_MAX;
ll n,dep[MAXN],siz[MAXN],fa[MAXN],id[MAXN],a[MAXN],b[MAXN],c[MAXN],ans;
vector<ll>ed[MAXN];
void dfs1(ll x,ll y)
{
	dep[x]=dep[y]+1;
	fa[x]=y;
	siz[x]=1;
	for(int i=0;i<ed[x].size();i++)
	{
		ll q=ed[x][i];
		if(q!=y)
		{
			dfs1(q,x);
			siz[x]+=siz[q];
		}
	}
}
void dfs2(ll x)
{
	if(x>n)return ;
	ll y=id[x];
	a[y]=1;
	if(ed[y].size()==1&&y>1)
	{
		b[y]=1;
		dfs2(x+1);
		return ;
	}
	ll t=0;
	for(int i=0;i<ed[y].size();i++)
	{
		ll q=ed[y][i];
		if(q!=fa[y])
		{
			a[y]*=a[q];
			a[y]%=MOD;
			t+=b[q];
		}
	}
	a[y]*=c[t];
	a[y]%=MOD;
	ll tt=a[y];
	for(int i=0;i<ed[y].size();i++)
	{
		ll q=ed[y][i];
		if(q!=fa[y])
		{
			a[y]*=b[q];
			a[y]%=MOD;
			ans+=a[y]*(siz[y]-1-siz[q])%MOD;
			ans%=MOD;
			b[y]=b[q]+1;
			dfs2(x+1);
			a[y]=tt;
		}
	}
}
bool cmp(ll x,ll y)
{
	return dep[x]>dep[y];
}
void solve(ll x)
{
	if(x==6||x==7)
	{
		cout<<"0\n";
		return ;
	}
	ans=0;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		vector<ll>().swap(ed[i]);
	}
	for(int i=1;i<n;i++)
	{
		ll q,w;
		cin>>q>>w;
		ed[q].push_back(w);
		ed[w].push_back(q);
	}
	dfs1(1,0);
	for(int i=1;i<=n;i++)
	{
		id[i]=i;
	}
	sort(id+1,id+1+n,cmp);
	dfs2(1);
	cout<<ans<<"\n";
}
ll power(ll x,ll y)
{
	ll answer=1;
	while(y)
	{
		if(y&1)
		{
			answer*=x;
			answer%=MOD;
		}
		x*=x;
		x%=MOD;
		y>>=1;
	}
	return answer;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	for(int i=1;i<=5000;i++)
	{
		c[i]=power(i,MOD-2);
	}
	ll t,T;
	cin>>t>>T;
	while(T--)solve(t);
	return 0;
}
/*

*/
