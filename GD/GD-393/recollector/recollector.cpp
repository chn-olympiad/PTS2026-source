#include<bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
#define fi first
#define se second
#define mkp make_pair
#define eb emplace_back
typedef long long ll;
bool FL0;
const int maxn=5002,mod=998244353;
int n,ans,sz[maxn],sn[maxn],tt;
vector<pii > f[maxn],pr[maxn],sf[maxn],tmp;
int ad(int x,int y){x+=y;return (x>=mod?x-mod:x);}
void adt(int &x,int y){x+=y;(x>=mod)&&(x-=mod);}
void clr(vector<pii > &qwq){vector<pii > emp;swap(qwq,emp);}
namespace Graph{
	int hd[maxn],cnt=0;
	void gini(){for(int i=1;i<=n;i++) hd[i]=0;cnt=0;}
	struct edge{int to,nxt;}e[maxn<<1];
	void ade(int from,int to){e[++cnt]={to,hd[from]};hd[from]=cnt;}
}using namespace Graph;
int qpow(int x,int pw=mod-2){
	int res=1;
	while(pw){
		if(pw&1) res=1ll*res*x%mod;
		x=1ll*x*x%mod;
		pw>>=1;
	}
	return res;
}
void dfs(int u,int fa){
	sz[u]=1,clr(f[u]);
	for(int i=hd[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		dfs(v,u);
		sz[u]+=sz[v];
	}
	if(sz[u]==1) return f[u].eb(mkp(1,1)),void();
//	cerr<<"dfs:"<<u<<'\n';
	tt=0;
	for(int i=hd[u];i;i=e[i].nxt) if(e[i].to^fa) sn[++tt]=e[i].to;
	if(tt==1){
		int v=sn[1];
		for(pii va:f[v]) f[u].eb(mkp(va.fi+1,va.se));
		return;
	}
	clr(pr[0]);pr[0].eb(mkp(0,1));
	for(int i=1;i<=tt;i++){
		int v=sn[i];clr(pr[i]);
		for(pii x:pr[i-1]) for(pii y:f[v]) pr[i].eb(mkp(ad(x.fi,y.fi),1ll*x.se*y.se%mod));
	}
	clr(sf[tt+1]);sf[tt+1].eb(mkp(0,1));
	for(int i=tt;i>=1;i--){
		int v=sn[i];clr(sf[i]);
		for(pii x:sf[i+1]) for(pii y:f[v]) sf[i].eb(mkp(ad(x.fi,y.fi),1ll*x.se*y.se%mod));
	}
	for(int i=1;i<=tt;i++){
		int v=sn[i];
		clr(tmp);
		for(pii x:pr[i-1]) for(pii y:sf[i+1]) tmp.eb(mkp(ad(x.fi,y.fi),1ll*x.se*y.se%mod));
		for(pii oth:tmp) for(pii va:f[v]){
			int sum=oth.fi,len=va.fi,win=1ll*oth.se*va.se%mod*len%mod*qpow(len+sum)%mod;
			adt(ans,1ll*win*(sz[u]-1-sz[v])%mod);
			f[u].eb(mkp(len+1,win)); 
		}
	}
	sort(f[u].begin(),f[u].end());
	int lst=-1,ps=0;
	clr(tmp);
	for(pii va:f[u]){
		if(va.fi!=lst){
			if(ps) tmp.eb(mkp(lst,ps));
			lst=va.fi,ps=va.se;
		}
		else adt(ps,va.se);
	}
	if(ps) tmp.eb(mkp(lst,ps));
	swap(f[u],tmp);
}
void sol(){
	cin>>n;
	gini();
	for(int i=1,u,v;i<n;i++) cin>>u>>v,ade(u,v),ade(v,u);
	ans=0;
	dfs(1,0);
	cout<<ans<<'\n'; 
}
bool FL1;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int Num,T;cin>>Num>>T;
	while(T--) sol();
	return 0;
}

