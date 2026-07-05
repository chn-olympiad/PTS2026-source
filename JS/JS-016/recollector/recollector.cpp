#include<stdio.h>
#include<vector>
#include<string.h>
#include<algorithm>
#define M 5005
using namespace std;
using ll=long long;
constexpr int P=998244353;
inline void upd(int &x,int y){if((x+=y)>=P) x-=P;}
inline ll pow(int x,int y){
	ll r=1,p=x;
	for(;y;y>>=1,(p*=p)%=P) if(y&1) (r*=p)%=P;
	return r;
}
vector<int> G[M];
int iv[M],fa[M];
int n,F[M][M],L[M][M],sz[M],md[M];
int w[M];
ll ans;
int T[M],cl[M],cr[M];
void dfs(int x,int fa){
	::fa[x]=fa;
	if(fa) G[x].erase(find(G[x].begin(),G[x].end(),fa));
	sz[x]=md[x]=1;
	if(!G[x].size()){
		F[x][1]=1;
		return;
	}
	for(int y:G[x]) dfs(y,x),md[x]=max(md[x],md[y]+1),sz[x]+=sz[y];
	L[0][0]=1;
	int rs=G[x].size();
	for(int i=0;i<rs;++i){
		int y=G[x][i];
		cl[i+1]=cl[i]+md[y];
		memset(L[i+1],0,cl[i+1]+1<<2);
		for(int j=0;j<=cl[i];++j) for(int k=0;k<=md[y];++k)
			upd(L[i+1][j+k],(ll)L[i][j]*F[y][k]%P);
	}
	memset(F[x],0,md[x]+1<<2);
	for(int i=0;i<rs;++i){
		int y=G[x][i];
		for(int j=0;j<=cl[rs];++j) w[j]=L[rs][j];
		ll d=pow(F[y][md[y]],P-2);
		for(int j=cl[rs];j>=md[y];--j){
			ll t=w[j]*d%P;
			T[j-md[y]]=t;
			for(int k=0;k<=md[y];++k) upd(w[j-k],P-t*F[y][md[y]-k]%P);
		}
		int ct=cl[rs]-md[y];
		for(int j=0;j<=ct;++j) for(int k=0;k<=md[y];++k){
			ll p=(ll)k*iv[j+k]%P,q=(ll)T[j]*F[y][k]%P;
			ans+=(P+1-p)*q%P*sz[y]%P;
			upd(F[x][k+1],p*q%P);
		}
	}
}
inline void solve(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i) G[i].clear();
	for(int i=1,u,v;i<n;++i) scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
	ans=0,dfs(1,0);
	printf("%lld\n",ans%P);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	iv[1]=1;
	for(int i=2;i<M;++i) iv[i]=(ll)(P-P/i)*iv[P%i]%P;
	int T;scanf("%*d%d",&T);
	while(T--) solve();
}