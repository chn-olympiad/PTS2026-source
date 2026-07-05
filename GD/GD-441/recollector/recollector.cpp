#include<bits/stdc++.h>
#define mod 998244353
#define int long long
using namespace std;
int qpow(int x,int k){
	if(k==0) return 1;
	int s=qpow(x,k/2);
	if(k%2) return ((s*s)%mod*x)%mod;
	else return (s*s)%mod;
}
struct edge{
	int next,to;
}e[10001];
int h[5001],l,p[5001];
void add(int x,int y){
	l++;
	e[l].to=y;
	e[l].next=h[x];
	h[x]=l;
}
int siz[5001],k[5001],msa[5001],f[5001];
int a[5001][5001];
int sp[5001];
void find(int u,int j,int pi,int si){
	if(j==-1){
		for(int i=h[u];~i;i=e[i].next){
			int to=e[i].to;
			if(to==f[u]) continue;
			int ki=pi*(sp[to]*p[si]%mod)%mod;
			k[to]=(k[to]+ki)%mod;
			a[u][sp[to]+1]+=ki;
			a[u][sp[to]+1]%=mod;
			msa[u]=max(msa[u],sp[to]+1);
		}
		return;
	}
	if(e[j].to==f[u]) find(u,e[j].next,pi,si);
	int v=e[j].to;
	for(int i=1;i<=msa[v];i++){
		if(!a[v][i]) continue;
		sp[v]=i;
		find(u,e[j].next,(pi*a[v][i])%mod,si+i);
	}
}
int ans=0;
void dfs(int u,int fa){
	siz[u]=1;
	f[u]=fa;
	int ps=0;
	for(int i=h[u];~i;i=e[i].next){
		int to=e[i].to;
		if(to==fa) continue;
		ps++;
		dfs(to,u);
		siz[u]+=siz[to];
	}
	if(!ps){
		a[u][1]=1;
		msa[u]=1;
		return;
	}
	find(u,h[u],1,0);
	for(int i=h[u];~i;i=e[i].next){
		int to=e[i].to;
		if(to==fa) continue;
		ans+=(998244354-k[to])*siz[to]%mod;
		ans%=mod;
	}
} 
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=5000;i++) p[i]=qpow(i,mod-2);
	int c,t;
	cin>>c>>t;
	while(t--){
		memset(h,-1,sizeof(h));
		memset(k,0,sizeof(k));
		memset(msa,0,sizeof(msa));
		memset(a,0,sizeof(a));
		l=0;
		int n;
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			add(x,y);
			add(y,x);
		}
		ans=0;
		dfs(1,0);
		cout<<ans<<endl;
	}
	
	return 0;
}
