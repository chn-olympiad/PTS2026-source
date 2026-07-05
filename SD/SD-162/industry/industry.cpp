#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <utility>
typedef unsigned long long ull;
typedef long long ll;
const ull N=100010;
ull c,n,q;
std::pair<ull,ull> e[N*3];
std::vector<std::pair<ull,ull>> g[N];
ull dis[N*3];
ull rk[N*3],hs[N*3];
bool vis[N*3];
bool cmp(std::vector<ull> a,std::vector<ull> b)
{
	ull mn=std::min(a.size(),b.size());
	for(ull i(0);i<mn;++i) if(hs[a[i]]!=hs[b[i]]) return rk[a[i]]<rk[b[i]];
	return a.size()<b.size();
}
ull flip(ull x)
{
	if(x<=n) return x;
	if((x-n)&1) return x+1;
	return x-1;
}
std::vector<ull> sn[N*3];
void dfs(ull u,ull faid)
{
	hs[faid]=1;
	for(auto pr:g[u])
	{
		ull v=pr.first,id=pr.second;
		if(id==flip(faid)) continue;
		sn[faid].push_back(id);
		if(!vis[id]) dfs(v,id);
		dis[faid]=std::max(dis[faid],dis[id]+1);
		hs[faid]=hs[faid]*hs[id];
	}
	++hs[faid];
}
std::vector<ull> tp[N];
namespace rt1
{
const ull lgN=20;
ull fa[N][lgN],dep[N];
void dfs0(ull u,ull ffff)
{
	fa[u][0]=ffff;dep[u]=dep[ffff]+1;
	for(ull j(1);j<=19;++j) fa[u][j]=fa[fa[u][j-1]][j-1];
	for(auto pr:g[u]) if(pr.first!=ffff) dfs0(pr.first,u);
}
ull lca(ull u,ull v)
{
	if(dep[u]<dep[v]) u^=v^=u^=v;
	for(ull i(19);~i;--i) if(dep[fa[u][i]]>=dep[v]) u=fa[u][i];
	if(u==v) return u;
	for(ull i(19);~i;--i) if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
ull dis(ull u,ull v) { return dep[u]+dep[v]-2*dep[lca(u,v)]; }
	
}
std::vector<ull> gpth(ull u,ull v,ull tp)
{
	if(u==v||tp==0) return std::vector<ull>({u});
	std::vector<ull> x({u}),y({v});
	ull l=rt1::lca(u,v);
	while(u!=l) u=rt1::fa[u][0],x.push_back(u);
	while(v!=l) v=rt1::fa[v][0],y.push_back(v);
	y.pop_back();
	std::reverse(y.begin(),y.end());
	for(ull i:y) x.push_back(i);
	return x;
}
std::vector<ull> res;
void dfss(ull u,ull fa)
{
	for(auto pr:g[u])
	{
		ull v=pr.first,id=pr.second;
		if(v==fa) continue;
		res.push_back(id);
		dfs(v,u);
	}
	
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%*u%llu",&n);
	for(ull i(1);i<n;++i)
	{
		ull u,v;
		scanf("%llu%llu",&u,&v);
		e[n+i*2-1]=std::pair<ull,ull>(u,v);
		e[n+i*2]=std::pair<ull,ull>(v,u);
		g[u].emplace_back(v,n+i*2-1);
		g[v].emplace_back(u,n+i*2);
	}
	rt1::dfs0(1,0);
	for(ull u(1);u<=n;++u) dfs(u,u),e[u]=std::pair<ull,ull>(0,u);
	for(ull i(1);i<=n*3-2;++i) tp[dis[i]].push_back(i);
	ull cnt=0;
	for(ull d(0);d<=n;++d)
	{
		std::stable_sort(tp[d].begin(),tp[d].end(),[&](ull i,ull j)
		{
			return cmp(sn[i],sn[j]);
		});
		for(ull i:tp[d]) rk[i]=++cnt;
	}
	scanf("%llu",&q);
	while(q--)
	{
		ull s,t,ox,oy,r;
		scanf("%llu%llu%llu%llu%llu",&s,&t,&ox,&oy,&r);
		if(r==1)
		{
			if(ox==0&&oy==0)
			{
				puts(s==t?"1":"0");
			}
			if(ox+oy==1)
			{
				puts("1");
			}
			if(ox+oy==2)
			{
				printf("%llu\n",rt1::dis(s,t)+1);
			}
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
