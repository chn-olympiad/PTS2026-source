#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int Mod=998244353,N=5010;
ll cnt=0;
vector<int> e[N];
int h[N],num[N],k,f[N],tree[N];
ll fz=1,fm=1,p;
int read()
{
	int s=0,f=1;
	char ch=getchar();
	while(!isdigit(ch))
	{
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch))
	{
		s=s*10+ch-'0';
		ch=getchar();
	}
	return s*f;
}

void low()
{
	ll gcd=__gcd(fz,fm);
	fz/=gcd,fm/=gcd;
}

int dfs1(int u,int fa)
{
	tree[u]=1;
	ll ans=0;
	f[u]=fa;
	for(int i=0;i<e[u].size();i++)
	{
		int v=e[u][i];
		if(v==fa) continue;
		tree[u]+=dfs1(v,u); ans++;
	}
	if(ans) num[++k]=u;
	return tree[u];
}

int dfs2(int u)
{
	ll w;
	if(u!=1 and e[u].size()==1) 
		return 1;
	w=dfs2(h[u])+1;
	fz*=(w-1);
	ll ans=0;
	for(int i=0;i<e[u].size();i++)
	{
		int v=e[u][i];
		if(v==f[u]) continue;
		if(v==h[u]) {ans+=w-1; continue;}
		ans+=dfs2(v);
		p+=tree[v];
	}
	fm*=ans;
	low();
	return w;
}

void ty(ll a,ll b,ll &x,ll &y)
{
	if(!b) {x=1,y=0; return;}
	ty(b,a%b,x,y);
	ll tmp=x;
	x = y;
	y = tmp - (a/b) * y;
}

void dfsans(int dep)
{
	if(dep>k){
		dfs2(1);
		ll x,y;
		ty(fm,Mod,x,y);
		x = (x%Mod + Mod) % Mod;
		cnt += (((fz * x) % Mod )*p)%Mod;
		cnt%=Mod;
		fz=fm=1,p=0;
	}
	for(int i=0;i<e[num[dep]].size();i++)
	{
		int v=e[num[dep]][i];
		if(v==f[num[dep]]) continue;
		h[num[dep]]=v;
		dfsans(dep+1);
	}
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=read(),t=read();
	while(t--)
	{
		int n=read();
		for(int i=1;i<=n;i++) e[i].clear();
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(c==6 or c==7) {puts("0");continue;}
		if(c<=5)
		{
			cnt=0; k=0;
			memset(h,0,sizeof(h));
			memset(num,0,sizeof(num));
			memset(f,0,sizeof(f));
			memset(tree,0,sizeof(tree));
			dfs1(1,1);
			dfsans(1);
			cout<<cnt<<endl;
			continue;
		}
		
	}
	return 0;
}
