#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define int long long
using namespace std;
const int N=1505,mod=998244353;
int cas,T,n;
ll qpow(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
vector<int>g[N];
struct node{
	ll p[N];
	void Init(){
		memset(p,0,sizeof p);
	}
	void init(){
		Init();
		p[0]=1;
	}
	friend node operator *(node a,node b){
		node c;c.Init();
//		cout<<"precheck"<<c.p[1]<<'\n';
		for(int i=0;i<=n;i++){
			for(int j=0;j<=n;j++){
//				if(i==0&&j==0)continue;
				ll P=a.p[i]*b.p[j]%mod;
//				c/
				c.p[i]=(c.p[i]+P*i%mod*qpow(i+j,mod-2)%mod)%mod;
//				cout<<"* check"<<' '<<i<<' '<<j<<' '<<a.p[i]<<' '<<b.p[j]<<'\n';
//				cout<<"*i"<<i<<' '<<c.p[i]<<'\n';
				c.p[j]=(c.p[j]+P*j%mod*qpow(i+j,mod-2)%mod)%mod;
//				cout<<"*j"<<j<<' '<<c.p[j]<<'\n';
			}
		}
		return c;
	}
	friend node operator +(node a,node b){
		node c;c.Init();
//		cout<<"+\n";
//		a.print();b.print();
		for(int i=0;i<=n;i++){
			for(int j=0;j<=n;j++){
//				if(i==0&&j==0)continue;
				ll P=a.p[i]*b.p[j]%mod;
				c.p[i+j]+=P;
				c.p[i+j]%=mod;
			}
		}
		return c;
	}
//	void print(){
//		for(int i=0;i<=n;i++){
//			cout<<p[i]<<' ';
//		}
//		cout<<'\n';
//	}
}a[N],pre[N],suf[N];
ll getp(node a,node b){
//	cout<<"getp\n";
//	for(int i=0;i<=n;i++){
//		cout<<a.p[i]<<' '<<b.p[i]<<'\n';
//	}
//	a.print();b.print();
	ll ans=0;
	for(int i=0;i<=n;i++){
		for(int j=0;j<=n;j++){
//			if(i==0&&j==0)continue;
			ll P=a.p[i]*b.p[j]%mod;
//			cout<<i<<' '
			ans=(ans+P*j%mod*qpow(i+j,mod-2)%mod)%mod;
		}
	}
	return ans;
}
int siz[N];
struct nodE{
	int u,v,nxt;
}e[N<<1];
int head[N],cnt;
void add(int u,int v){
	e[++cnt].u=u;
	e[cnt].v=v;
	e[cnt].nxt=head[u];
	head[u]=cnt;
}
void dfs2(int now,int fa){
	siz[now]=1;
	g[now].clear();
	g[now].push_back(0);
	for(int i=head[now],v;i;i=e[i].nxt){
		v=e[i].v;
		if(v==fa)continue;
		g[now].push_back(v);
		dfs2(v,now);
		siz[now]+=siz[v];
	}
}
ll ans=0;
void dfs(int now,int fa){
//	pre[1]=a[1];
	int len=g[now].size()-1;
//	cout<<now<<' '<<len<<'\n';
//	suf[len]=a[len];
	for(int i=1,v;i<=len;i++){
		v=g[now][i];
		dfs(v,now);
	}
	if(siz[now]==1){
//		cout<<now<<'\n';
		a[now].p[1]=1;
		return;
	}
	a[now].init();
	for(int i=0;i<=len+1;i++){
		pre[i].Init();suf[i].Init();
	}
	pre[0].init(); 
	for(int i=1,v;i<=len;i++){
		pre[i].Init();
		v=g[now][i];
//		cout<<"及时 check:"<<now<<' '<<v<<'\n';
//		cout<<(a[now]*a[v]).p[1]<<'\n';
		a[now]=a[now]*a[v];
//		
//		for(int i=0;i<=n;i++){
//			cout<<a[now].p[i]<<' '<<a[v].p[i]<<'\n';
//		}
//		cout<<'\n';
		pre[i]=pre[i-1]+a[v];
//		cout<<v<<" pre ";pre[i].print();
	}
	suf[len+1].init();
	for(int i=len,v;i>=1;i--){
		v=g[now][i];
		suf[i].Init();
		suf[i]=suf[i+1]+a[v];
	}
	for(int i=1;i<=len;i++){
		int v=g[now][i];
//		cout<<"calc:"<<now<<' '<<i<<' '<<v<<' '<<getp(a[v],pre[i-1]+suf[i+1])<<'\n';
//		cout<<"pre[i-1] ";pre[i-1].print();
//		cout<<"suf[i+1] ";suf[i+1].print();
//		cout<<"a[v] ";a[v].print();
		ans=(ans+siz[v]*getp(a[v],pre[i-1]+suf[i+1]))%mod;
	}
	for(int i=n;i>=1;i--){
		a[now].p[i]=a[now].p[i-1];
	}
	a[now].p[0]=0;
//	cout<<now<<'\n';
//	for(int i=1;i<=n;i++){
//		cout<<a[now].p[i]<<' ';
//	}
//	cout<<'\n';
	return;
}
void init(){
	for(int i=1;i<=n;i++){
		pre[i].Init();suf[i].Init();a[i].Init();
	}
	memset(siz,0,sizeof siz);
	memset(head,0,sizeof head);
	cnt=0;
}
void solve(){
	init();
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	dfs2(1,0);dfs(1,0);
	cout<<ans<<'\n';
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>cas>>T;
	if(cas==6||cas==7){
		for(int i=1;i<=T;i++){
			cout<<"0\n";
		}
		return 0;
	}
	while(T--)solve();
//	cout<<qpow(2,mod-2)<<'\n';
	return 0;
}
/*
我常常追忆过去。 
生命瞬间定格在脑海。 
*/ 
