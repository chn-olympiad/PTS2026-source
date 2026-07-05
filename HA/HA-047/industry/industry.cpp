#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=1e5+10;
ll s,t,n,m,cnt,T,c,r,ans,ox,oy;
ll daan[2010][2010],head[N],nxt[N],to[N],jjb[N],top[N],deep[N],siz[N],f[N],son[N];
vector<ll> a,b;
struct node
{
	ll num,cnt;
	string o;
	vector<ll> t;
	operator<(const node &a)const
	{
		return a.o<o;
	}
}ee[2010];
void add(ll u,ll v)
{
	nxt[++cnt]=head[u];
	head[u]=cnt;
	to[cnt]=v;
}
void dfs11(ll now,ll fa)
{
	deep[now]=deep[fa]+1,siz[now]=1,f[now]=fa;
	ll see=0;
	for(ll i=head[now];i;i=nxt[i])
	{
		ll v=to[i];
		if(v==fa)continue;
		dfs11(v,now);
		if(siz[v]>see)
		{
			see=siz[v];
			son[now]=v;
		}
		siz[now]+=siz[v];
	}
}
void dfs22(ll now,ll fa,ll topp)
{
	top[now]=topp;
	if(!son[now])return ;
	dfs22(son[now],now,topp);
	for(ll i=head[now];i;i=nxt[i])
	{
		ll v=to[i];
		if(v==fa||v==son[now])continue;
		dfs22(v,now,v);
	}
}
ll lon(ll u,ll v)
{
	ll uu=u,vv=v;
	while(top[u]!=top[v])
	{
		if(deep[top[u]]<deep[top[v]])
		{
			swap(u,v);
		}
		u=f[top[u]];
	}
	if(deep[v]<deep[u])
	{
		swap(v,u);
	}
	return deep[uu]+deep[vv]-deep[u]*2+1;
}
void dfs(ll now,ll fa)
{
	vector<string> jn;
	jn.clear();
	for(ll i=head[now];i;i=nxt[i])
	{
		ll v=to[i];
		if(v==fa)continue;
		dfs(v,now);
		for(ll j=0;j<ee[v].t.size();j++)
		{
			ee[now].t.push_back(ee[v].t[j]);
		}
	}
	for(ll i=0;i<ee[now].t.size();i++)
	{
		jn.push_back(ee[ee[now].t[i]].o);
	}
	sort(jn.begin(),jn.end());
	for(ll i=jn.size()-1;i>=0;i--)
	{
		ee[now].o+=jn[i];
	}
	for(ll i=0;i<ee[now].o.size();i++)
	{
		ee[now].o[i]++;
	}
	ee[now].t.push_back(now);
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%lld%lld",&c,&n);
	for(ll i=1;i<n;i++)
	{
		ll u,v;
		scanf("%lld%lld",&u,&v);
		jjb[v]++,jjb[u]++;
		if(jjb[v]>1)
		{
			m=v;
		}
		if(jjb[u]>1)
		{
			m=u;
		}
		add(u,v),add(v,u);
	}
	scanf("%lld",&T);
	if(c==1)
	{
		while(T--)
		{
			ans=0;
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(ox&&s!=t)
			{
				if(t!=m&&s!=m)a.push_back(m);
				a.push_back(t);
			}
			a.push_back(s);
			if(oy&&s!=t)
			{
				if(t!=m&&s!=m)b.push_back(m);
				b.push_back(s);			
			}
			b.push_back(t);
			for(ll i=0;i<a.size();i++)
			{
				for(ll j=0;j<b.size();j++)
				{
					ll du=0;
					if(a[i]==b[j])
					{
						du=1;
					}
					else if(a[i]==m||b[j]==m)
					{
						du=2;
					}
					else
					{
						du=3;
					}
					if(du<=r)
					{
						ans++;
					}
				}
			}
			printf("%lld\n",ans);
			a.clear(),b.clear();
		}		
	}
	else if(c==2)
	{
		dfs11(1,0),dfs22(1,0,1);
		while(T--)
		{
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(ox&&oy)
			{
				printf("%lld\n",lon(s,t));
			}
			else if(s==t||(ox|oy))
			{
				printf("1\n");
			}
			else
			{
				printf("0\n");
			}
		}		
	}
	else if(c==3||c==4)
	{
		dfs11(1,0),dfs22(1,0,1);
		while(T--)
		{
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(lon(s,t)==2)
			{
				printf("1\n");
			}
			else
			{
				printf("0\n");
			}
		}		
	}
	else
	{
		for(ll i=1;i<=n;i++)
		{
			dfs11(i,0);
			for(ll j=1;j<=n;j++)
			{
				ee[j].t.clear(),ee[j].num=j,ee[j].o="";
				if(siz[j]==1)
				{
					ee[j].o="a";
				}
			}
			dfs(i,0);
			sort(ee+1,ee+1+n);
			for(ll j=1;j<=n;j++)
			{
				ee[j].cnt=ee[j-1].cnt;
				if(ee[j].o!=ee[j-1].o)ee[j].cnt++;
				daan[i][ee[j].num]=ee[j].cnt;
			}
		}
		while(T--)
		{
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(daan[s][t]<=r)
			{
				printf("1\n");
			}
			else
			{
				printf("0\n");
			}
		}	
	}
	return 0;
}
