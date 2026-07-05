#include<bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
using namespace std;
const int N=1e5+10;
int KSCD_,n,q,key,res[N],p[N],pre[N],dn,dfn[N],s[N],cf[N]; bool lf[N];
vector <int> e[N],va,vb,vc,w[N];
struct nod{int y,r,id;};
vector <nod> ask[N];
unordered_map <short,bool> ma[N];
int solA(int x,int y)
{
	if(x==key) return y==key?1:2;
	return y==x?1:(y==key?2:3);
}
bool cmp(int i,int j)
{
	if(lf[i]&&lf[j]) return 0;
	if(lf[i]||lf[j]) return lf[j];
	if(dfn[i]>=dfn[j]&&dfn[i]<dfn[j]+s[j]) return 0;
	if(dfn[j]>=dfn[i]&&dfn[j]<dfn[i]+s[i]) return 1;
	if(ma[i].count(j)) return ma[i][j];
	int rf=2,si=w[i].size(),sj=w[j].size();
	for(int k=0;k<min(si,sj);k++)
	{
		if(cmp(w[i][k],w[j][k])) {rf=1; break;}
		if(cmp(w[j][k],w[i][k])) {rf=0; break;}
	}
	if(rf==2)
	{
		if(si!=sj) rf=(si>sj);
		else rf=(cf[i]>cf[j]);
	}
	ma[i][j]=rf; return rf;
}
void dfs(int u,int fat)
{
	w[u].clear(),s[u]=1,cf[u]=0,dfn[u]=++dn,p[dn]=u;
	if(fat&&e[u].size()==1u) {cf[u]=lf[u]=1; return;}
	for(int v:e[u]) if(v!=fat)
	{
		dfs(v,u),s[u]+=s[v];
		if(lf[v]) cf[u]++;
		else w[u].pb(v);
	}
	sort(w[u].begin(),w[u].end(),cmp);
}
int fa[N],son[N],d[N],top[N];
void dfs0(int u,int fat)
{
	s[u]=1,d[u]=d[fat]+1,fa[u]=fat;
	for(int v:e[u]) if(v!=fat)
	{
		dfs0(v,u),s[u]+=s[v];
		if(s[v]>s[son[u]]) son[u]=v;
	}
}
void dfs1(int u,int to)
{
	top[u]=to,dfn[u]=++dn;
	if(!son[u]) return;
	dfs1(son[u],to);
	for(int v:e[u]) if(v!=fa[u]&&v!=son[u]) dfs1(v,v);
}
int dis(int x,int y)
{
	int tr=d[x]+d[y]+1;
	while(top[x]!=top[y])
	{
		if(d[top[x]]<d[top[y]]) swap(x,y);
		x=fa[top[x]];
	}
	return tr-2*min(d[x],d[y]);
}
int main()
{
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout); 
	cin>>KSCD_>>n;
	for(int i=1,u,v;i<n;i++) cin>>u>>v,e[u].pb(v),e[v].pb(u);
	cin>>q;
	if(KSCD_==1)
	{
		for(int i=1;i<=n;i++) if((int)e[i].size()==n-1) key=i;
		while(q--)
		{
			int s,t,ox,oy,r,tr=0; cin>>s>>t>>ox>>oy>>r;
			va.clear(),vb.clear(),vc.clear();
			if(s==t) vc.pb(s);
			else
			{
				vc.pb(key);
				if(s!=key) vc.pb(s);
				if(t!=key) vc.pb(t);
			}
			if(ox) va=vc;
			else va.pb(s);
			if(oy) vb=vc;
			else vb.pb(t);
			for(int x:va) for(int y:vb) tr+=(solA(x,y)<=r);
			cout<<tr<<'\n';
		}
		return 0;
	}
	if(KSCD_==2)
	{
		dfs0(1,0),dfs1(1,1);
		while(q--)
		{
			int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
			if(!ox&&!oy) cout<<(s==t)<<'\n';
			else if(ox&&oy) cout<<dis(s,t)<<'\n';
			else cout<<1<<'\n';
		}
		return 0;
	}
	for(int i=1,s,t,ox,oy,r;i<=q;i++) cin>>s>>t>>ox>>oy>>r,ask[s].pb({t,r,i});
	for(int i=1;i<=n;i++) if(ask[i].size())
	{
		for(int j=1;j<=n;j++) ma[j].clear(),lf[j]=0;
		dn=0,dfs(i,0);
		for(nod te:ask[i])
		{
			int cc=0;
			for(int j=1;j<=n;j++) if(j!=te.y&&!lf[j]&&cmp(j,te.y))
			{
				cc++;
				if(cc>=te.r) break;
			}
			res[te.id]+=(cc<te.r);
		}
	}
	for(int i=1;i<=q;i++) cout<<res[i]<<'\n';
	return 0;
}
