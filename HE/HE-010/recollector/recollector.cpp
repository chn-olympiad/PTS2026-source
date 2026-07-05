#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,ans,inv[5010],siz[5010],f[5010][5010],g[5010],h[5010];
int F[5010],G[5010];
vector<int> v[5010];
const int mod=998244353;
int q_pow(int x,int y){
	if(!y) return 1;
	int z=q_pow(x,y>>1);
	if(y&1) return z*z%mod*x%mod;
	else return z*z%mod; 
}
void dfs(int x,int fa){
	siz[x]=1;
	if(v[x].size()==(fa>0)){
		f[x][1]=1;
		return;
	}
	for(int i=0;i<v[x].size();i++){
		if(v[x][i]==fa){
			v[x].erase(v[x].begin()+i);
			break;
		}
	}
	for(auto y:v[x]) dfs(y,x);
	g[0]=1; g[1]=0;
	for(int i=0;i<v[x].size();i++){
		int y=v[x][i];
		for(int j=0;j<=siz[x]+siz[y];j++) h[j]=0;
		for(int j=0;j<=siz[x];j++){
			for(int k=0;k<=siz[y];k++){
				h[j+k]=(h[j+k]+g[j]*f[y][k])%mod;
			}
		}
		siz[x]+=siz[y];
		for(int j=0;j<=siz[x];j++) g[j]=h[j];
	}
	for(int j=0;j<=siz[x];j++) f[x][j]=0;
	for(int i=0;i<v[x].size();i++){
		int y=v[x][i];
		int p=0;
		while(!f[y][p] && p<siz[y]) p++;
		for(int j=p;j<=siz[y];j++) F[j-p]=f[y][j];
		for(int j=p;j<=siz[x];j++) G[j-p]=g[j];
		int LenF=siz[y]-p,LenG=siz[x]-p;
		int W=q_pow(F[0],mod-2);
		for(int j=0;j<=siz[x]-siz[y];j++){
			int w=G[j];
			for(int k=1;k<=j && k<=LenF;k++) w=(w-F[k]*h[j-k])%mod;
			h[j]=w*W%mod;
		}
		for(int j=0;j<=siz[y];j++){
			int W=j*f[y][j]%mod,sum=0;
			for(int k=0;k<=siz[x]-siz[y];k++) sum=(sum+h[k]*inv[j+k])%mod;
			f[x][j+1]=(f[x][j+1]+sum*W)%mod;
			ans=(ans+(siz[x]-siz[y]-1)*sum%mod*W)%mod;
		}
	}
}
signed main(){
//	system("fc recollector7.ans recollector.out"); return 0;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int T,x,y;
	cin>>T>>T;
	while(T--){
		cin>>n; ans=0;
		for(int i=1;i<=n;i++) inv[i]=q_pow(i,mod-2);
		for(int i=1;i<n;i++){
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,0);
		ans=(ans%mod+mod)%mod;
		cout<<ans<<'\n';
		for(int i=1;i<=n;i++) v[i].clear();
	}
	return 0;
}
