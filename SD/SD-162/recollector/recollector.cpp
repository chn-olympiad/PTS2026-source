#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
typedef unsigned long long ull;
typedef long long ll;
const ull md=998244353;
ull fp(ull a,ull b)
{
	ull res=1;
	for(;b;b>>=1,a=a*a%md) if(b&1) res=res*a%md;
	return res;
}
const ull N=5010;
ull c,T;
ull n;
ull sz[N];
std::vector<ull> g[N],sn[N];
ull f[N][N];
std::vector<ull> vld[N];
ull ans;
ull inv[N*N],fac[N*N],ifc[N*N];
void initfac(ull n)
{
	fac[0]=1;
	for(ull i(1);i<=n;++i) fac[i]=fac[i-1]*i%md;
	ifc[n]=fp(fac[n],md-2);
	for(ull i(n);i>=1;--i) ifc[i-1]=ifc[i]*i%md;
	for(ull i(1);i<=n;++i) inv[i]=fac[i-1]*ifc[i]%md;
}
void dfs2(ull u,ull i)
{
	static ull l[N];
	if(i==sn[u].size())
	{
		ull pr=1,sl=0;
		for(ull j(0);j<sn[u].size();++j) pr=pr*f[sn[u][j]][l[j]]%md,sl+=l[j],sl%=md;
		for(ull j(0);j<sn[u].size();++j)
		{
			ull t=pr*l[j]%md*inv[sl]%md;
			(f[u][l[j]+1]+=t)%=md;
			(ans+=(1-l[j]*inv[sl]%md+md)%md*pr%md*sz[sn[u][j]]%md)%=md;
		}
		return ;
	}
	for(ull j:vld[sn[u][i]])
	{
		if(f[sn[u][i]][j]==0) continue;
		l[i]=j;
		dfs2(u,i+1);
	}
}
void dfs(ull u,ull fa)
{
	sz[u]=1;
	for(ull v:g[u])
	{
		if(v==fa) continue;
		dfs(v,u);
		sz[u]+=sz[v];
		sn[u].push_back(v);
	}
	ull t=1;
	for(ull v:sn[u])
	{
		t=t*vld[v].size();
		if(t>100000000) t=100000001;
	}
//	if(t>10000) fprintf(stderr,"%llu\n",t);
	if(t*sn[u].size()<=100000000) dfs2(u,0);
	else
	{
//		 fprintf(stderr,"%llu\n",t);
		static ull tmp[N*N],tmp2[N*N];
		for(ull j(0);j<=n*n;++j) tmp[j]=0;
		tmp[0]=1;
		ull cnt=0;
		for(ull vp:sn[u])
		{
			if(vld[vp].empty()) ++cnt;
			else
			{
				for(ull j(0);j<=n*n;++j) tmp2[j]=tmp[j],tmp[j]=0;
				for(ull j(0);j<=n*n;++j)
				{
					if(tmp2[j]==0) continue;
					for(ull i:vld[vp])
					{
						if(i+j<=n*n) (tmp[i+j]+=tmp2[j]*f[vp][i]%md)%=md;
					}
				}
			}
		}
		for(ull v0:sn[u])
		{
			for(ull j(0);j<=n*n;++j) tmp2[j]=tmp[j],tmp[j]=0;
			if(vld[v0].empty()) --cnt;
			if(cnt==0&&vld[v0].size())
			{
				for(ull i:vld[v0]) f[v0][i]=fp(f[v0][i],md-2);
				for(ull j(n*n);~j;--j)
				{
					tmp[j]=tmp2[j+vld[v0].back()];
					for(ull i:vld[v0])
					{
						if(i==vld[v0].back()) continue;
						tmp[j]-=tmp[j+i]*f[v0][i]%md;
					}
					tmp[j]=tmp[j]*f[v0][vld[v0].back()]%md;
				}
				for(ull i:vld[v0]) f[v0][i]=fp(f[v0][i],md-2);
			}
			for(ull lv0:vld[v0])
			{
				ull t=0;
				for(ull s(0);s<=n*n;++s)
				{
					if(tmp[s]==0) continue;
					(t+=f[v0][lv0]*lv0%md*inv[lv0+s]%md*tmp[s]%md)%=md;
				}
				(f[u][lv0+1]+=t)%=md;
				(ans+=(sz[u]-1-sz[v0])%md*t%md)%=md;
			}
			if(vld[v0].empty()) ++cnt;
		}
	}
	if(sz[u]==1) (++f[u][1])%=md;
	for(ull j(0);j<=n;++j) if(f[u][j]) vld[u].push_back(j);
	std::sort(vld[u].begin(),vld[u].end());
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%llu%llu",&c,&T);
	initfac(5000*5000);
	while(T--)
	{
		scanf("%llu",&n);ans=0;
		memset(f,0,sizeof(f));
		for(ull i(1);i<=n;++i) g[i].resize(0),sn[i].resize(0),vld[i].resize(0);
		for(ull i(1);i<n;++i)
		{
			ull u,v;
			scanf("%llu%llu",&u,&v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		printf("%llu\n",ans);
	}
	fclose(stdin);
	fclose(stdout);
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
 sum E(x)
=sum{<u,v>} sz_v P(<u,v>)
P(<u,v>)=sum (mul{u,v'} p_v',lv') lv/sum lv'
P(u,l)=sum [lv=l-1] (mul{u,v'} p_v',lv') lv/sum lv'

T(n)<=max sum T(p)+mul N(p)

very hard to data?
*/
