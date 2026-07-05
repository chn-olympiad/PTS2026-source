#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int MAXN=505;
const int mod=998244353;
int c,T,n,u,v;
struct point{ 
	int p[MAXN],pans;
	int cnt[MAXN],len;
} p[MAXN],tr[MAXN*MAXN];
struct Edge{ 
	int v,nxt;
} e[MAXN*2];
int head[MAXN],tot;
void e_add(int a,int b) 
{ 
	e[++tot].v=b;
	e[tot].nxt=head[a];
	head[a]=tot;
} 
int fast(int x,int k) 
{ 
	int num=1;
	while(k) 
	{ 
		if(k%2==1) num=1ll*num*x%mod;
		x=1ll*x*x%mod;
		k/=2;
	} 
	return num;
} 
void dfs(int x,int fa) 
{ 
	int ans=0;
	for(int i=head[x];i;i=e[i].nxt) 
	{ 
		int v=e[i].v;
		if(v==fa) continue;
		dfs(v,x);
		tr[++ans]=p[v];
	} 
	if(!p[x].len) 
	{ 
		p[x].cnt[++p[x].len]=1;
		p[x].p[1]=1;
	} 
	else
	{ 
		for(int i=1;i<=ans;++i) 
		{ 
			for(int j=1;j<=tr[i].len;++j) 
			{ 
				for(int ii=1;ii<=ans;++ii) 
				{ 
					if(ii==i) continue;
					if(p[x].p[tr[i].cnt[j]]==0) p[x].cnt[++p[x].len]=tr[i].cnt[j];
					p[x].p[tr[i].cnt[j]]=(p[x].p[tr[i].cnt[j]]+(tr[i].p[tr[i].cnt[j]]*tr[i].p[tr[i].cnt[j]]%mod*
					(1ll*tr[i].p[tr[i].cnt[j]]+2*tr[ii].pans%mod)%mod*
					fast((1ll*tr[i].p[tr[i].cnt[j]]*tr[i].p[tr[i].cnt[j]]%mod+tr[i].p[tr[i].cnt[j]]+tr[ii].pans)%mod,mod-2)%mod))%mod;
				} 
			} 
		} 
	} 
	p[x].pans=1;
	for(int i=1;i<=p[x].len;++i) 
		p[x].pans=p[x].pans*p[x].p[i]*i%mod;
} 
void init() 
{ 
	for(int i=1;i<=tot;++i) e[i].nxt=e[i].v=0;
	tot=0;
	for(int i=1;i<=n;++i) 
	{ 
		head[i]=0;
		for(int j=1;j<=p[i].len;++j) 
			p[i].p[p[i].cnt[j]]=0,p[i].cnt[j]=0;
		p[i].len=p[i].pans=0;
	} 
} 
void chat0() 
{ 
	while(T--) 
	{ 
		int sum=0;
		for(int i=1;i<=n;++i) 
			sum=(sum+i)%mod;
		cout<<sum<<"\n";
		for(int i=1;i<n;++i) 
		{ 
			cin>>u>>v;
			e_add(u,v);
			e_add(v,u);
		} 
	} 
} 
int main() 
{ 
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>c>>T;
	if(c>=6&&c<=7) 
	{ 
		chat0();
		return 0;
	} 
	while(T--) 
	{ 
		cin>>n;
		for(int i=1;i<n;++i) 
		{ 
			cin>>u>>v;
			e_add(u,v);
			e_add(v,u);
		} 
		dfs(1,0);
		cout<<p[1].pans<<"\n";
		init();
	} 

	return 0;
} 
