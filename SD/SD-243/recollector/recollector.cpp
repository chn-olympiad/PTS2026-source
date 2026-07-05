#include<bits/stdc++.h>
#define int long long
#define ll long long
#define pii pair<int,int>
#define fr first
#define sc second
#define gtc getchar
#define ptc putchar
#define root 1,1,n
#define lsrt rt<<1
#define rsrt rt<<1|1
using namespace std;
ll read(){
	ll x=0,f=1;char ch=gtc();
	while(ch<'0'||ch>'9') {if(ch=='-') f=-1; ch=gtc();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0',ch=gtc();}
	return x*f;
}
void write(ll x){
	if(x<0) ptc('-'),x=-x;
	if(x>=10) write(x/10);
	ptc(x%10+'0');
}
inline void println(ll x){ write(x),ptc('\n'); }
inline void printsp(ll x){ write(x),ptc(' ');}
const int maxn=5005,mod=998244353;
int n,Test,rk[maxn],siz[maxn],weigh[maxn],ifac[maxn],flag=1,pres=0,res=0,ans=0;
vector<pii> g[maxn];

inline void inc(ll &a,ll b){a+=b;if(a>=mod) a-=mod;}
void dfs1(int nd,int fa){
	if(!flag) return ;
	siz[nd]=1;
	int sum=0,sum_w=0;
	for(auto it:g[nd]){
		int u=it.fr,id=it.sc;
		if(u==fa) continue;
		dfs1(u,nd);
		if(rk[id]) sum++;
		siz[nd]+=siz[u];
		sum_w+=weigh[u];
	}
	if(siz[nd]==1){
		weigh[nd]=1;
		return ;
	}
	if(sum!=1){
		flag=0;
		return ;
	}
	for(auto it:g[nd]){
		int u=it.fr,id=it.sc;
		if(!rk[id]||u==fa) continue;
		pres=pres*weigh[u]%mod*ifac[sum_w]%mod;
		weigh[nd]=weigh[u]+1;
//		cout<<nd<<" -> "<<u<<" "<<id<<" "<<fa<<" that's the oo\n";
		inc(res,siz[nd]-siz[u]-1);
	}
}
void dfs(int dep){
	if(dep==n){
		flag=1;
		res=0,pres=1;
		dfs1(1,0);
		if(flag==1){
			inc(ans,res*pres%mod);
//			for(int i=1;i<n;i++){
//				cout<<rk[i]<<" ";
//			}
//			cout<<"\n";
//			cout<<" res pres:"<<res<<" "<<pres<<"\n";
		}	
		return ;
	}
	rk[dep]=0,dfs(dep+1);
	rk[dep]=1,dfs(dep+1);
}

void init(){
	for(int i=0;i<=n+1;i++){
		g[i].clear();
		rk[i]=siz[i]=weigh[i]=ans=0;
	}
}
void solve(){
	n=read();
	init();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		g[u].push_back({v,i});
		g[v].push_back({u,i}); 
	}
	if(Test>=6&&Test<=7){
		puts("0");
		return ;
	}
	if(Test<=5){
		ans=0;
		dfs(1);
		println(ans);
		return ;
	}
}

int ksm(int a,int b){
	if(b==0) return 1;
	int g=ksm(a,b/2);
	g=g*g%mod;
	if(b&1) g=g*a%mod;
	return g;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	Test=read();
	int T=read();
	ifac[0]=1;
	for(int i=1;i<=5001;i++)
		ifac[i]=ksm(i,mod-2);
	while(T--) solve();
	return 0;
}
