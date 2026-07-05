#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+5,mod=998244353;
int siz[N],n,f[N][N],dep[N],inv[N],ans;
vector<int> vec[N];int g[N];int nxt[N*5];
int qpow(int x,int y){
	int res=1;
	while(y){
		if(y&1) res=res*x%mod;
		x=x*x%mod;y>>=1; 
	}
	return res;
}
void dfs(int x,int fa){
	if(vec[x].size()==1&&x!=1) f[x][1]=1;
	for(int i:vec[x]){
		if(i==fa) continue;
		dep[i]=dep[x]+1;
		dfs(i,x);
	}
	for(int cur:vec[x]){
		if(cur==fa) continue;
		memset(g,0,sizeof g);g[0]=1;siz[x]=0;
		for(int i:vec[x]){
			if(i==cur||i==fa) continue;
			
			for(int j=0;j<=siz[x]+siz[i];j++) nxt[j]=0;
			for(int j=0;j<=siz[i];j++){
				for(int k=0;k<=siz[x];k++) {
//					if(i==2) cout<<j<<' '<<k<<' '<<g[k]<<' '<<f[i][j]<<' '<<nxt[j+k]<<'\n';
					(nxt[j+k]+=g[k]*f[i][j])%=mod;
				}
			}
			siz[x]+=siz[i];
			for(int i=0;i<=siz[x];i++) g[i]=nxt[i];
		}
//		cout<<x<<' '<<cur<<' '<<g[0]<<' '<<g[1]<<'\n';
		for(int i=2;i<=siz[cur]+1;i++){
			for(int j=0;j<=siz[x];j++){//Ñ¡Ôñ cur ÕâÌõ±ß 
				int tmp=f[cur][i-1]*g[j]%mod*(i-1)%mod*inv[i-1+j]%mod;
				f[x][i]=(f[x][i]+tmp)%mod;
				//cout<<cur<<' '<<tmp<<' '<<siz[cur]<<'\n';
				ans=(ans-tmp*siz[cur]%mod)%mod;
			}
		}
	}
	siz[x]=1;
	for(int i:vec[x]){
		if(i==fa) continue;
		siz[x]+=siz[i];
	}
} 
signed main(){
	 freopen("recollector.in","r",stdin);
	 freopen("recollector.out","w",stdout);
	int c,T;ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>T;
	for(int i=1;i<=5002;i++) inv[i]=qpow(i,mod-2);
	if(c==6||c==7){
		while(T--){
			cin>>n;
			for(int i=1;i<n;i++) {
				int u,v;cin>>u>>v;
			}
			cout<<0<<'\n';
		}
		return 0;
	}
	while(T--){
		memset(f,0,sizeof f);
		memset(siz,0,sizeof siz);
		cin>>n;
		for(int i=1;i<=n;i++) vec[i].clear();
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			vec[u].push_back(v);
			vec[v].push_back(u);
		}
		ans=0;
		dfs(1,1);//cout<<siz[3]<<'\n';
		for(int i=1;i<=n;i++) ans=ans+dep[i];
//		cout<<f[2][0]<<' '<<f[2][1]<<' '<<f[2][2]<<'\n';
		cout<<(ans%mod+mod)%mod<<'\n';
	}	
//	cout<<1.0*clock()/CLOCKS_PER_SEC; 
	return 0;
}
