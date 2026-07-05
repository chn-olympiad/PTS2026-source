#include<bits/stdc++.h>
#define ll long long
#define un unsigned
using namespace std; 
const un ll base=19260817;
ll wdnmdwrnmmp,n,m;
struct ed
{
	ll v,next;
}edge[200005];
ll head[100005],cnt,d[100005];
void add(ll u,ll v)
{
	edge[++cnt].v=v;edge[cnt].next=head[u];head[u]=cnt;++d[u];
	edge[++cnt].v=u;edge[cnt].next=head[v];head[v]=cnt;++d[v];
}
ll f[100005][20],lg[100005],dep[100005];
void dfs(ll id)
{
	for(ll i=head[id];i;i=edge[i].next)
	{
		ll v=edge[i].v;
		if(v==f[id][0])continue;
		dep[v]=dep[id]+1;
		f[v][0]=id;
		for(ll j=1;j<=lg[dep[v]];++j)f[v][j]=f[f[v][j-1]][j-1];
		dfs(v);
	}
}
ll get_lca(ll u,ll v)
{
	if(u==v)return u;
	if(dep[u]<dep[v])swap(u,v);
	for(ll i=lg[dep[u]];i>=0;--i)
		if(dep[f[u][i]]>=dep[v])
		u=f[u][i];
	if(u==v)return u;
	for(ll i=lg[dep[u]];i>=0;--i)
		if(f[u][i]!=f[v][i])
		u=f[u][i],v=f[v][i];
	return f[u][0];
}
map<vector<ll>,ll>to;
ll tot;
ll rk[2005];
struct px                                                                           
{
	vector<ll>a;
	vector<un ll>hs;
	void init(vector<ll>v)
	{
		a=v;
		vector<un ll>().swap(hs);
		hs.resize(a.size());
		for(ll i=0;i<a.size();++i)hs[i]=(i?hs[i-1]:0)*base+a[i];
	}
	bool operator<(const px&b)const
	{
		if(!a.size()&&!b.a.size())return 0;
		ll l=0,r=min(b.a.size()-1,a.size()-1),res=-1;
		while(l<=r)
		{
			ll mid=l+r>>1;
			if(b.hs[mid]==hs[mid])l=mid+1;
			else r=mid-1,res=mid;
		}
		if(res==-1)	return a.size()<b.a.size();
		else return rk[a[res]]<rk[b.a[res]];
	}
}s[2005];
ll uid[2005];
ll md[2005];
vector<ll>k[2005];
void dsf(ll id,ll fa)
{
	vector<ll>now;
	md[id]=1;
	for(ll i=head[id];i;i=edge[i].next)
	{
		ll v=edge[i].v;
		if(v==fa)continue;
		dsf(v,id);
		now.emplace_back(uid[v]);
		md[id]=max(md[id],md[v]+1);
	}
	sort(now.begin(),now.end());
	if(!to.count(now))to[now]=++tot,s[tot].init(now);
	uid[id]=to[now];
}
bool cmp(ll a,ll b)
{
	return rk[a]>rk[b];
}
bool cmps(ll a,ll b)
{
	return s[a]<s[b];
}
bool vis[2005];
void get_rk(ll u)
{
	tot=0;to.clear();
	for(ll i=1;i<=n;++i)k[i].clear();
	dsf(u,0);
	for(ll i=1;i<=n;++i)k[md[i]].emplace_back(uid[i]),vis[i]=0;
	ll cot=0;
	for(ll i=1;i<=n;++i)
	{
		vector<ll>ls;
		for(auto it:k[i])
			if(!vis[it])
			vis[it]=1,ls.emplace_back(it);
		for(auto it:ls)
		sort(s[it].a.begin(),s[it].a.end(),cmp),s[it].init(s[it].a);
		sort(ls.begin(),ls.end(),cmps);
		for(auto it:ls)rk[it]=++cot;
		
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>wdnmdwrnmmp>>n;
	ll u,v;
	for(ll i=2;i<=n;++i)cin>>u>>v,add(u,v),lg[i]=lg[i>>1]+1;
	dep[1]=1;
	dfs(1);
	if(wdnmdwrnmmp==2)
	{
		cin>>m;
		ll s,t,os,ot,r;
		while(m--)
		{
			cin>>s>>t>>os>>ot>>r;
			ll res=1,c=get_lca(s,t);
			if(os&&ot)res+=dep[s]+dep[t]-2*dep[c];
			if(s!=t&&!os&&!ot)res=0;
			cout<<res<<'\n';
		}
	}
	else if(5<=wdnmdwrnmmp&&wdnmdwrnmmp<=8)
	{
		cin>>m;
		ll s,t,os,ot,r;
		while(m--)
		{
			cin>>s>>t>>os>>ot>>r;
			ll res=1;
			get_rk(s);
			for(ll i=1;i<=n;++i)
				res+=(rk[uid[i]]>rk[uid[t]]);
			cout<<(res<=r)<<'\n';
		}
	}
}//写一颗平衡树可以获得整整 16pts /lh
//评价为傻逼 OI 迟早药丸   
//再斗三十年又何妨？ 
//太他妈狠了 