#include <bits/stdc++.h>

namespace solve
{
	class mint
	{
	private:
		constexpr static long long mod=998244353;
		long long v;
	public:
		mint(long long x=0):v(x%mod){if(v<0)v+=mod;}
		friend mint pow(mint a,long long b)
		{
			mint r(1);
			for(;b;b>>=1,a*=a)
				if(b&1) r*=a;
			return r;
		}
		mint inv(){return pow(*this,mod-2);}
		friend mint operator+(mint a,mint b){return mint(a.v+b.v);}
		friend mint operator-(mint a,mint b){return mint(a.v-b.v);}
		friend mint operator*(mint a,mint b){return mint(a.v*b.v);}
		friend mint operator/(mint a,mint b){return a*b.inv();}
		mint operator+=(mint r){return *this=*this+r;}
		mint operator-=(mint r){return *this=*this-r;}
		mint operator*=(mint r){return *this=*this*r;}
		mint operator/=(mint r){return *this=*this/r;}
	};
	int n;
	std::vector<std::vector<int>> T;
	std::vector<std::vector<mint>> f,g;
	void dfs1(int u,int _f=0)
	{
		int max=0,sum=0;
		for(int v:T[u]) if(v!=_f)
		{
			dfs1(v,u);
			int l=f[v].size()-1;
			max=std::max(max,l);
			sum+=l;
		}
		f[u].resize(max+2);
		g[u].resize(sum+1);
		if(max==0) {f[u][1]=1;return;}
		g[u][0]=1;
		for(int v:T[u]) if(v!=_f)
			for(int i=sum;i>=0;i--)
			{
				g[u][i]=0;
				for(int j=1;j<=i;j++)
					g[u][i]+=g[u][i-j]*f[v][j];
			}
		for(int v:T[u]) if(v!=_f)
		{
			for(int i=0;i<=sum;i--)
			{
				g[u][i]=0;
				for(int j=1;j<=i;j++)
					g[u][i]+=g[u][i-j]*f[v][j];
			}
		}
	}
	void main(int _id)
	{
		std::cin>>n;
		T.assign(n+1,{});
		f.assign(n+1,{});
		g.assign(n+1,{});
		for(int i=1,u,v;i<n;i++)
		{
			std::cin>>u>>v;
			T[u].push_back(v);
			T[v].push_back(u);
		}
	}
}

int main()
{
#define _PROBLEM_T "recollector"
#if 1
	freopen(_PROBLEM_T".in","r",stdin);
	freopen(_PROBLEM_T".out","w",stdout);
#endif
	int c,T;
	std::cin>>c>>T;
	while(T--) solve::main(c);
	return 0;
}