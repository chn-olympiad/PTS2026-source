#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
bool MB1;
const int N=5010,MOD=998244353;
int n,m;
vector<int> p[N];
inline void add(int &x,int y){
	x+=y;
	if(x>=MOD) x-=MOD;
}
inline void mul(int &x,int y){
	x*=y;x%=MOD;
}
int fac[N],ifac[N],inv[N];
int fast_pow(int x,int num){
	int ans=1;
	while(num){
		if(num&1) ans=ans*x%MOD;
		x=x*x%MOD;
		num>>=1;
	} 
	return  ans;
}
void init(int n){
	fac[0]=1;
	for(int i=1;i<=n;i++) fac[i]=fac[i-1]*i%MOD;
	ifac[n]=fast_pow(fac[n],MOD-2);
	for(int i=n;i>=1;i--) ifac[i-1]=ifac[i]*i%MOD;
	for(int i=1;i<=n;i++) inv[i]=ifac[i]*fac[i-1]%MOD;
}
int siz[N],ans=0;
int dp[N][N],lmax[N],pre[N][N],suc[N][N],pmax[N],smax[N];
void dfs(int x,int f){
	siz[x]=1;lmax[x]=1;
	int cnt=0;
	for(int i=0;i<p[x].size();i++){
		int y=p[x][i];
		if(y==f) continue;
		dfs(y,x);
		lmax[x]=max(lmax[x],lmax[y]+1);
		siz[x]+=siz[y];
		cnt++;
	}
	if(p[x].size()==1&&f!=0){
		dp[x][1]=1;
		return ;
	}
	pre[0][0]=1;
	int now=0,sum=0;
	for(int i=0;i<p[x].size();i++){
		int y=p[x][i];
		if(y==f) continue;
		now++;sum+=lmax[y];pmax[now]=pmax[now-1]+lmax[y];
		for(int l=0;l<=sum-lmax[y];l++){
			for(int k=0;k<=lmax[y];k++){
				add(pre[now][l+k],pre[now-1][l]*dp[y][k]%MOD); 
			}
		}
	}
	suc[now+1][0]=1;sum=0;
	for(int i=p[x].size()-1;i>=0;i--){
		int y=p[x][i];
		if(y==f) continue;
		sum+=lmax[y];smax[now]=smax[now+1]+lmax[y];
		for(int l=0;l<=sum-lmax[y];l++){
			for(int k=0;k<=lmax[y];k++){
				add(suc[now][l+k],suc[now+1][l]*dp[y][k]%MOD); 
			}
		}
		now--;
	}
	now=0;
	for(int i=0;i<p[x].size();i++){
		int y=p[x][i];
		if(y==f) continue;
		now++;
		for(int l=1;l<=lmax[y]+1;l++){	
			for(int k=0;k<=sum-lmax[y];k++){
				int tmp=0;
				for(int z=0;z<=pmax[now-1];z++){
					add(tmp,pre[now-1][z]*suc[now+1][k-z]%MOD);
				}
				add(dp[x][l],dp[y][l-1]*(l-1)%MOD*inv[k+l-1]%MOD*tmp%MOD);
				add(ans,dp[y][l-1]*(l-1)%MOD*inv[k+l-1]%MOD*tmp%MOD*(siz[x]-siz[y]-1)%MOD);
			}
		}
	}
	for(int i=0;i<=now+1;i++){
		for(int j=0;j<=sum;j++) pre[i][j]=suc[i][j]=0;
		pmax[i]=smax[i]=0;
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;cin>>x>>y;
		p[x].push_back(y);
		p[y].push_back(x);
	}
	ans=0;
	dfs(1,0);
	cout<<ans<<endl;
	for(int i=1;i<=n;i++) p[i].clear();
	for(int i=0;i<=n+1;i++){
		for(int j=0;j<=n+1;j++) dp[i][j]=0;
		lmax[i]=0;
	}
}

bool MB2;
void start(){
	#ifdef GNF
	freopen("1.in","r",stdin);
	//freopen("1.out","w",stdout);
	#endif
}
void end(){
	cerr<<endl;
	cerr<<fixed<<setprecision(3)<<(double)clock()/CLOCKS_PER_SEC*1000.0<<"ms"<<endl;
	cerr<<fixed<<setprecision(3)<<(double)abs(&MB2-&MB1)/1024.0/1024.0<<"MB"<<endl;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	start();
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	init(N-10);
	while(t--) solve();
	
	
	end();
}
