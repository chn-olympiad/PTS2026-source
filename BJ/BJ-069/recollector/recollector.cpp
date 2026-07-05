#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
template<typename T>
void chkmx(T &x,const T y){if(x<y)x=y;}
template<typename T>
void chkmn(T &x,const T y){if(y<x)x=y;}
#define pu push_back
#define rsz resize
typedef vector<int> poly;
const int N=5005,Mod=998244353;
ll qpow(ll d,ll c){
	ll ret=1;if(c<0)c+=Mod-1;
	for(;c;c>>=1,d=d*d%Mod)
		if(c&1) ret=ret*d%Mod;
	return ret;
}
ll fc[N],ifc[N],inv[N];
void Init(int n){
	fc[0]=1;
	for(int i=1;i<=n;i++)
		fc[i]=fc[i-1]*i%Mod;
	ifc[n]=qpow(fc[n],-1);
	for(int i=n;i>=1;i--)
		ifc[i-1]=ifc[i]*i%Mod;
	for(int i=1;i<=n;i++)
		inv[i]=ifc[i]*fc[i-1]%Mod;
}
vector<int> a[N];
poly f[N];
poly operator*(poly x,poly y){
	poly z(x.size()+y.size()-1);
	for(int i=0;i<x.size();i++){
		if(!x[i]) continue;
		for(int j=0;j<y.size();j++)
			z[i+j]=(z[i+j]+(ll)x[i]*y[j])%Mod;
	}
	return z;
}
int n,sz[N],dep[N];ll ans;
void Add(int &x,const int y){x+=y;if(x>=Mod)x-=Mod;}
void Solve(poly g,int x,int l,int r,int lst){
	if(l==r){
		int i=a[x][l];
		if(i==lst) return;
		// printf("%d  %d:  ",x,i);
		// for(auto j:g) printf("%d ",j);printf("\n");
		for(int k=0;k<f[i].size();k++){
			int F=(ll)f[i][k]*k%Mod;
			if(!F) continue;
			for(int j=0;j<g.size();j++){
				ll p=(ll)g[j]*F%Mod*inv[k+j]%Mod;
				ans=(ans+p*(sz[x]-sz[i]-1))%Mod;
				Add(f[x][k+1],p);
			}
		}
		return;
	}
	int mid=l+r>>1;
	poly cp=g;
	for(int id=l;id<=mid;id++){
		int i=a[x][id];
		if(i==lst) continue;
		// printf("%d %d\n",x,i);
		g=g*f[i];
	}
	// printf("%d %d %d: \n",x,l,r);
	// for(auto i:g) printf("%d ",i);printf("\n");
	Solve(g,x,mid+1,r,lst);
	g=cp;
	for(int id=mid+1;id<=r;id++){
		int i=a[x][id];
		if(i==lst) continue;
		g=g*f[i];
	}
	// printf("%d %d %d: \n",x,l,r);
	// for(auto i:g) printf("%d ",i);printf("\n");
	Solve(g,x,l,mid,lst);
}
void Dfs(int x,int lst){
	sz[x]=1;dep[x]=1;
	for(auto i:a[x]) if(i!=lst){
		Dfs(i,x);sz[x]+=sz[i];
		chkmx(dep[x],dep[i]+1);
	}
	f[x].rsz(dep[x]+1);
	if(x!=1&&a[x].size()==1){f[x][1]=1;return;}
	poly g(1,1);
	Solve(g,x,0,a[x].size()-1,lst);
	// printf("%d  \n",x);
	// for(auto i:f[x]) printf("%d ",i);printf("\n");
}
void work(){
	for(int i=0;i<N;i++){
		a[i].clear();
		f[i].clear();
	}
	ans=0;
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		a[u].pu(v);a[v].pu(u);
	}
	if(n==1){printf("%d\n",0);return;}
	Dfs(1,0);
	printf("%lld\n",ans);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	Init(N-1);
	int Tid,T;scanf("%d%d",&Tid,&T);
	while(T--) work();
	return 0;
}
/*36627833*/