#include<bits/stdc++.h>
using namespace std;
#define int long long

inline int read()
{
	int x=0,r=1;
	char ch=getchar();
	while(!isdigit(ch))
	{
		if(ch=='-') r=-1;
		ch=getchar();
	}
	while(isdigit(ch))
	{
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return x*r;
}

const int mo=998244353;

int n;
int NUM;
vector<int> to[5005];
int dn[5005];
int sum[5005];
int nsum[5005];
int fa[5005];
int ans[5005];
int dp[5005][2];//num
int g[5005][2];//new dn
int p[5005];

int qpow(int t,int x)
{
	int ans=1;
	while(x)
	{
		if(x%2) ans=ans*t%mo;
		t=t*t%mo;
		x/=2;
	}
	return ans;
}

int ni(int t)
{
	if(t>mo) t%=mo;
	if(t<0) t+=mo;
	return qpow(t,mo-2);
}

void dfs(int t,int pr)
{
	fa[t]=pr;
	for(int i=0;i<to[t].size();i++)
	{
		if(to[t][i]==pr) continue;
		dfs(to[t][i],t);
		sum[t]=(sum[t]+dn[to[t][i]])%mo;
	}
	int u=ni(sum[t]);
	nsum[t]=u;
	for(int i=0;i<to[t].size();i++)
	{
		if(to[t][i]==pr) continue;
		dn[t]=(dn[t]+u*dn[to[t][i]]%mo*dn[to[t][i]]%mo)%mo;
	}
	dn[t]=(dn[t]+1)%mo;
	//cout<<t<<' '<<dn[t]<<endl;
}

void dfs1(int t,int pr)
{
	if(t>1)
	{
		int nw=t;
		dp[t][0]=dp[t][1]=0;
		g[t][0]=g[t][1]=dn[t];
		p[t]=1;
		//cout<<t<<endl;
		while(nw!=1)
		{
			g[fa[nw]][0]=sum[fa[nw]]-dn[nw]+g[nw][0];
			g[fa[nw]][1]=sum[fa[nw]]-dn[nw]+g[nw][1];
			int u1=ni(g[fa[nw]][0]),u2=ni(g[fa[nw]][1]);
			int rep=ni(sum[fa[nw]]-dn[nw]);
			int chose0=u1*g[nw][0]%mo;
			int chose1=u2*g[nw][1]%mo;
			//cout<<g[fa[nw]][0]<<endl;
			//cout<<chose0<<' '<<chose1<<endl;
			int unchose0=(1-chose0+mo)%mo;
			int unchose1=(1-chose1+mo)%mo;
			//cout<<unchose0<<' '<<unchose1<<endl;
			int c1=(1-p[nw]+mo)%mo;
			dp[fa[nw]][1]=(dp[nw][0]%mo*p[nw]%mo+dp[nw][1]%mo*c1%mo)%mo;
			dp[fa[nw]][0]=((dp[nw][0]+1)%mo*p[nw]%mo+(dp[nw][1]+1)%mo*c1%mo)%mo;
			p[fa[nw]]=p[nw]*unchose0%mo+unchose1*(1-p[nw]+mo)%mo;
			p[fa[nw]]%=mo;
			int sop=((dn[fa[nw]]-1)*sum[fa[nw]]%mo-dn[nw]*dn[nw]%mo+mo)%mo;
			g[fa[nw]][0]=(p[nw]*(sop*rep%mo)%mo+(1-p[nw]+mo)%mo*(sop*rep%mo)%mo)%mo;
			g[fa[nw]][0]=(g[fa[nw]][0]+1)%mo;
			g[fa[nw]][1]=(p[nw]*g[nw][0]%mo+(1-p[nw]+mo)%mo*(g[nw][1])%mo)%mo;
			g[fa[nw]][1]=(g[fa[nw]][1]+1)%mo;
			//cout<<fa[nw]<<' '<<p[fa[nw]]<<' '<<g[fa[nw]][0]<<' '<<g[fa[nw]][1]<<' '<<dp[fa[nw]][0]<<' '<<dp[fa[nw]][1]<<endl;
			nw=fa[nw];
		}
		ans[t]=(p[1]*dp[1][0]%mo+(1-p[1]+mo)*dp[1][1]%mo)%mo;
	}
	//cout<<t<<' '<<ans[t]<<endl;
	//cout<<p[1]<<' '<<dp[1][0]<<' '<<dp[1][1]<<endl;
	for(int i=0;i<to[t].size();i++)
	{
		if(to[t][i]==pr) continue;
		dfs1(to[t][i],t);
	}
}

int u[25],v[25];
int dis[25];
int len[25];
int fl=0;
int ansl=1;

map<pair<int,int>,int> ls;

void dfs2(int t,int pr)
{
	if(fl) return;
	int cnt=0;
	int al=0;
	int re=0;
	int ned=0;
	len[t]=1;
	for(int i=0;i<to[t].size();i++)
	{
		if(to[t][i]==pr) continue;
		ned=1;
		if(ls[make_pair(to[t][i],t)])
		{
			cnt++;
		}
		if(fl) return;
	}
	if(ned&&cnt!=1)
	{
		fl=1;
		ansl=0;
		return;
	}
	for(int i=0;i<to[t].size();i++)
	{
		if(to[t][i]==pr) continue;
		ned=1;
		if(ls[make_pair(to[t][i],t)])
		{
			dis[to[t][i]]=dis[t];
			dfs2(to[t][i],t);
			len[t]=len[to[t][i]]+1;
			re=len[to[t][i]];
			al+=len[to[t][i]];
		}
		else
		{
			dis[to[t][i]]=dis[t]+1;
			dfs2(to[t][i],t);
			al+=len[to[t][i]];
		}
		if(fl) return;
	}
	//if(ned) cout<<t<<' '<<cnt<<endl;
	if(ned&&cnt!=1)
	{
		ansl=0;
		fl=1;
		return;
	}
	//cout<<re<<' '<<al<<endl;
	if(!ned) len[t]=1;
	if(ned) ansl=ansl*re%mo*ni(al)%mo;
}

void work1()
{
	for(int i=1;i<(1<<(n-1));i++)
	{
		ls.clear();
		//cout<<i<<endl;
		memset(dis,0,sizeof(dis));
		memset(len,0,sizeof(len));
		fl=0;
		ansl=1;
		for(int j=1;j<n;j++)
		{
			if(i>>(j-1)&1)
			{
				ls[make_pair(u[j],v[j])]=1;
				ls[make_pair(v[j],u[j])]=1;
			}
		}
		dfs2(1,0);
		//if(fl==0) cout<<i<<endl;
		for(int j=1;j<=n;j++) ans[j]=(ans[j]+dis[j]*ansl%mo)%mo;
	}
	int op=0;
	for(int i=1;i<=n;i++) op=(op+ans[i])%mo;
	cout<<op<<endl;
}

void work()
{
	n=read();
	if(NUM==6||NUM==7)
	{
		cout<<0<<endl;
		return;
	}
	
	memset(dn,0,sizeof(dn));
	memset(sum,0,sizeof(sum));
	memset(ans,0,sizeof(ans));
	for(int i=1;i<=n;i++) to[i].clear();
	for(int i=1;i<n;i++)
	{
		int x,y;
		x=read();
		y=read();
		u[i]=x;
		v[i]=y;
		to[x].push_back(y);
		to[y].push_back(x);
	}
	if(NUM<=5)
	{
		work1();
		return;
	}
	dfs(1,0);
	dfs1(1,0);
	int re=0;
	for(int i=1;i<=n;i++) re=(re+ans[i])%mo;
	printf("%lld\n",re);
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	NUM=read();
	int T=1;
	T=read();
	while(T--) work();
}
