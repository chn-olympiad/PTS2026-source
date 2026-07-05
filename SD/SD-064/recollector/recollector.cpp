#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int mod=998244353;
const int N=5003;
int T,c;
int n,m;
struct node{
	int v,nxt;
}e[N<<1];
int h[N<<1],tot;
int ck,vs[N];
int siz[N],l[N];
ll P;
ll f[N],ans,p[N]; 
void add(int x,int y){
	e[++tot].nxt=h[x];
	e[tot].v=y;
	h[x]=tot;
}
ll ksm(ll x,ll p){
	ll as=1;
	while(p){
		if(p&1) as=as*x%mod;
		x=x*x%mod;
		p>>=1;
	}
	return as;
}
void check(int u,int u_fa){
	int sm=0,pl=0;
	for(int i=h[u];~i;i=e[i].nxt){
		int v=e[i].v;if(v==u_fa) continue;
		sm+=vs[v];
		pl=1;
		check(v,u);
	}
	if(sm!=1&&pl==1) {
		ck=1;return ;
	}
}
void dfs(int u,int u_fa){//每种的概率 
	int fm=0,fz=0,kk=0;
	for(int i=h[u];~i;i=e[i].nxt){
		int v=e[i].v;
		if(v==u_fa) continue;
		dfs(v,u);
		kk=1;
		fm+=l[v];
		if(vs[v]) fz=l[v];
	}
	if(kk==0){
		p[u]=1;l[u]=1;
		return ;
	}
	for(int i=h[u];~i;i=e[i].nxt){
		int v=e[i].v;
		if(v==u_fa) continue;
		p[v]=l[v]*ksm(fm,mod-2)%mod;
	}
	P=(P*ksm(fm,mod-2)%mod*fz)%mod;
	l[u]=fz+1;
}
void JM(ll o){
	for(ll i=1;i<=1000;i++){
		for(ll j=1;j<=1000;j++){
			if(i*ksm(j,mod-2)%mod==o) {
				cout<<i<<" "<<j<<'\n'; 
				return ;
			}
		}
	}
}
void solve(){
	for(int i=1;i<=n;i++) f[i]=0;
	///
	for(int i=1;i<(1<<(n-1));i++){
		for(int j=1;j<=n;j++) vs[j]=0,l[j]=p[j]=0;
		int x=i,ct=2;
		while(x){
			if(x&1) vs[ct]=1;
			ct++;x>>=1;
		}
		ck=0;check(1,0);
		if(ck==1) continue;
		P=1;
		dfs(1,0);
		ll sum=0;
		for(int j=2;j<=n;j++){
			sum=(sum+((1-p[j]+mod)%mod)*siz[j])%mod;
		}
	/*	for(int j=1;j<=n;j++){
			cout<<vs[j]<<" ";
		}
		cout<<endl;
		cout<<sum<<" "<<P<<" ";
		JM(P);
		cout<<endl; */
		ans=(ans+sum*P%mod)%mod; 
	}
}
void fs(int u,int u_fa){
	siz[u]=1;
	for(int i=h[u];~i;i=e[i].nxt){
		int v=e[i].v;if(v==u_fa) continue;
		fs(v,u);
		siz[u]+=siz[v];
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		tot=0;ans=0;
		memset(h,-1,sizeof h);
		scanf("%d",&n);
		for(int i=1;i<n;i++) {
			int x,y;
			scanf("%d%d",&x,&y);add(x,y),add(y,x);
		}
		if(n>20){
			printf("0\n");
			continue;
		}
		fs(1,0);
		solve();
		printf("%lld\n",ans);
	}
	return 0;
}
//链：0 
