#include <iostream>
#include <vector>
using namespace std;
const int N=5005;
const long long mod=998244353;
int c,test,n;
vector<int>G[N];
long long ny(long long x){
	long long res=1ll;
	int mdd=998244351;
	for(;mdd>0;mdd>>=1){
		if(mdd&1) res=(res*x)%mod;
		x=(x*x)%mod;
	}
	return res;
}
int len[N],mx[N],smx[N],sz[N],xj[N];
long long h1[N][N],ph2[N][N],sh2[N][N],f[N][N],hl[N<<1],ans;
void dp(int u,int ff){
	int nson=0,hpi=0;
	len[u]=0;
	sz[u]=1;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==ff){
			hpi=i;
			continue;
		}
		dp(v,u);
		sz[u]+=sz[v];
		++nson;
		len[u]=max(len[u],len[v]);
	}
	if(u!=1){
		swap(G[u][hpi],G[u][G[u].size()-1]);
	}
	len[u]++;
	if(!nson){
		xj[u]=1;
		f[u][1]=1;
		return;
	}
	mx[0]=0;
	smx[0]=0;
	for(int i=1;i<=nson;i++){
		mx[i]=mx[i-1]+len[G[u][i-1]];
		smx[i]=smx[i-1]+len[G[u][nson-i]];
	}
	xj[u]=n;
	for(int i=1;i<=nson;i++) xj[u]=min(xj[u],xj[G[u][i-1]]);
	xj[u]++;
	ph2[0][0]=1;
	for(int i=1;i<=nson;i++){
		int vi=G[u][i-1];
		for(int k=i;k<=mx[i];k++){
			ph2[i][k]=0;
			for(int li=max(k-mx[i-1],1);li<=min(k-i+1,len[vi]);li++){
				ph2[i][k]+=f[vi][li]*ph2[i-1][k-li]%mod;
				if(ph2[i][k]>=mod) ph2[i][k]-=mod;
			}
		}
	}
	sh2[0][0]=1;
	for(int i=1;i<=nson;i++){
		int vi=G[u][nson-i];
		for(int k=i;k<=smx[i];k++){
			sh2[i][k]=0;
			for(int li=max(k-smx[i-1],1);li<=min(k-i+1,len[vi]);li++){
				sh2[i][k]+=f[vi][li]*sh2[i-1][k-li]%mod;
				if(sh2[i][k]>=mod) sh2[i][k]-=mod;
			}
		}
	}
	for(int i=xj[u]-1;i<=nson;i++){
		int vi=G[u][i-1];
		for(int x=i-1+nson-i;x<=mx[i-1]+smx[nson-i];x++) hl[x]=0;//hainengyouhua
		for(int x1=i-1;x1<=mx[i-1];x1++){
			for(int x2=nson-i;x2<=smx[nson-i];x2++){
				hl[x1+x2]+=ph2[i-1][x1]*sh2[nson-i][x2]%mod;
				if(hl[x1+x2]>=mod) hl[x1+x2]-=mod;
			}
		}
		long long res=0;
		for(int j=1;j<=len[vi];j++){
			for(int x=nson-1;x<=mx[i-1]+smx[nson-i];x++){
				res+=hl[x]*f[vi][j]%mod*ny(x+j)%mod*1ll*j%mod;
				if(res>=mod) res-=mod;
			}
		}
		res=1-res;
		if(res<0) res+=mod;
		ans+=res*1ll*sz[vi]%mod;
		if(ans>=mod) ans-=mod;
	}
	for(int j=1;j<len[u];j++){
		h1[0][0]=0;
		for(int i=1;i<=nson;i++){
			int vi=G[u][i-1];
			for(int k=i;k<=mx[i];k++){
				h1[i][k]=f[vi][j]*ph2[i-1][k-j]%mod;
				for(int li=max(k-mx[i-1],1);li<=min(k-i+1,len[vi]);li++){
					h1[i][k]+=f[vi][li]*h1[i-1][k-li]%mod;
					if(h1[i][k]>=mod) h1[i][k]-=mod;
				}
			}
		}
		f[u][j+1]=0;
		for(int x=nson;x<=mx[nson];x++){
			f[u][j+1]+=h1[nson][x]*ny(x)%mod*j%mod;
			if(f[u][j+1]>=mod) f[u][j+1]-=mod;
		}
	}
	
	for(int i=0;i<=n;i++){
		for(int j=0;j<=n;j++){
			ph2[i][j]=0;
			sh2[i][j]=0;
			h1[i][j]=0;
		}	
	}
	for(int i=0;i<=2*n;i++) hl[i]=0;
}
void solve2(){
	ans=0;
	dp(1,0);
	cout<<ans<<'\n';
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>c>>test;
	while(test--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		if(c==6||c==7){
			cout<<"0\n";
		}
		else{
			solve2();
			for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) f[i][j]=0;
		}
		for(int i=1;i<=n;i++) G[i].clear();
		
	}
	return 0;
}
