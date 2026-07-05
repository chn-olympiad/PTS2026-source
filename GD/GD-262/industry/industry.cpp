#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef unsigned long long ULL;
const LL N=1e5+10;
LL lim,n,m;
vector<int> e[N];
int F[N];
ULL hsh[N],msk=978125798612987641;
int cmp(int u,int v)//a>b=1,a=b=0,a<b=-1
{
	if(!u||!v) return u==v?0:(u>v)-(u<v);
	if(hsh[u]==hsh[v]&&lim>4) return 0;
	int Lu=e[u].size(),Lv=e[v].size();
	for(int i=0,j=0,p,q;i<Lu||j<Lv;i++,j++)
	{
		if(e[u][i]==F[u]) i++;
		if(e[v][j]==F[v]) j++;
		p=(i<Lu?e[u][i]:0);
		q=(j<Lv?e[v][j]:0);
		F[p]=u,F[q]=v;
		int res=cmp(p,q);
		if(res!=0) return res;
	}
	return 0;
}
int deco;
bool cmp1(int u,int v)
{
	if(F[deco]==u||F[deco]==v) return (F[deco]==v);
	return cmp(u,v)>=0;
}
void dfs0(int u,int fa)
{
	F[u]=fa; hsh[u]=1;
	for(auto v:e[u]) if(v!=fa) dfs0(v,u),hsh[u]*=hsh[v];
	hsh[u]+=msk;
	deco=u; sort(e[u].begin(),e[u].end(),cmp1);
}
int dep[N],jp[N][17],dfn[N],Dt,mxD;
void dfs1(int u,int fa)
{
	jp[u][0]=fa; dep[u]=dep[fa]+1; dfn[u]=++Dt;
	for(int i=1;i<17;i++) jp[u][i]=jp[jp[u][i-1]][i-1];
	for(auto v:e[u]) if(v!=fa) dfs1(v,u);
}
int LCA(int u,int v)
{
	if(u==v) return u;
	if(dfn[u]>dfn[v]) swap(u,v);
	for(int i=16;i>=0;i--)
		if(dfn[jp[v][i]]>dfn[u])
			v=jp[v][i];
	return jp[v][0];
}
int dis(int u,int v) { return dep[u]+dep[v]-dep[LCA(u,v)]*2; }
void query()
{
	LL u,v,ou,ov,r;
	scanf("%lld%lld%lld%lld%lld",&u,&v,&ou,&ov,&r);
	if(lim==1)
	{
		vector<LL> X={u},Y={v},t;
		t.push_back(u);
		if(u!=v)
		{
			t.push_back(v);
			if(u!=mxD&&v!=mxD) t.push_back(mxD);
		}
		if(ou) X=t;
		if(ov) Y=t;
		LL ans=0;
		for(auto x:X) for(auto y:Y)
		{
			int res=0;
			if(x==mxD) res=(y==x?1:2);
			else res=(y==x?1:(y==mxD?2:3));
			ans+=(res<=r);
		}
		printf("%lld\n",ans);
		return;
	}
	if(lim==2)
	{
		if(!ou&&!ov) printf("%d\n",u==v);
		else if(ou&&ov) printf("%d\n",dis(u,v)+1);
		else printf("1\n");
		return;
	}
	if((ou+ov==0))
	{
		dfs0(u,0);
		int sum=1;
		for(int z=1;z<=n&&sum<=r;z++) sum+=(cmp(z,v)==1);
		printf("%d\n",sum<=r);
	}
	else printf("[nailong]\n");
}
void init()
{
	dfs1(1,0);
	for(int i=1;i<=n;i++) if(e[i].size()>e[mxD].size()) mxD=i;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%lld",&lim);
	scanf("%lld",&n);
	for(int i=1,u,v;i<n;i++)
		scanf("%d%d",&u,&v),e[u].push_back(v),e[v].push_back(u);
	init();
	scanf("%lld",&m);
	while(m--) query();
	return 0;
}
