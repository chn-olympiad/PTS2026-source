#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=1510,mod=998244353,inf=0x3f3f3f3f3f3f3f3f;
int c,t,n,hd[N],ver[2*N],nxt[2*N],idx,sz[N],f[N][N],g[N][N],mind[N],maxd[N],pre[N][N],suf[N][N],h[N],inv[N],pr[N][N],sf[N][N],e[N];
void add(int u,int v){
	ver[++idx]=v;
	nxt[idx]=hd[u];
	hd[u]=idx;
}
int ksm(int x,int y){
	int sum=1;
	while(y){
		if(y&1) sum=sum*x%mod;
		x=x*x%mod;
		y>>=1; 
	}
	return sum;
}
void dfs(int p,int fa){
	vector <int> s;
	s.push_back(0);
	sz[p]=1,mind[p]=inf,maxd[p]=0;
	for(int i=hd[p];i;i=nxt[i]){
		int v=ver[i];
		if(v==fa) continue;
		dfs(v,p);
		sz[p]+=sz[v];
		mind[p]=min(mind[p],mind[v]);
		maxd[p]=max(maxd[p],maxd[v]);
		s.push_back(v);
	}
	mind[p]++,maxd[p]++;
	if(s.size()==1){
		mind[p]=maxd[p]=1;
		f[p][1]=0,g[p][1]=1;
		return;
	}
	pre[0][0]=1;
	int low=0,lim=0;
	for(int i=1;i<(int)s.size();i++){
		int v=s[i]; 
		low+=mind[v],lim+=maxd[v];
		for(int j=low;j<=lim;j++) for(int k=mind[v];k<=maxd[v];k++) pre[i][j]=(pre[i][j]+pre[i-1][j-k]*g[v][k]%mod)%mod,pr[i][j]=(pr[i][j]+pr[i-1][j-k]*g[v][k]%mod+pre[i-1][j-k]*f[v][k]%mod)%mod;
	}
	low=0,lim=0;
	suf[s.size()][0]=1; 
	for(int i=(int)s.size()-1;i;i--){
		int v=s[i];
		low+=mind[v],lim+=maxd[v];
		for(int j=low;j<=lim;j++) for(int k=mind[v];k<=maxd[v];k++) suf[i][j]=(suf[i][j]+suf[i+1][j-k]*g[v][k]%mod)%mod,sf[i][j]=(sf[i][j]+sf[i+1][j-k]*g[v][k]%mod+suf[i+1][j-k]*f[v][k]%mod)%mod;
	}
	for(int i=1;i<(int)s.size();i++){
		int v=s[i];
		for(int j=low-mind[v];j<=lim-maxd[v];j++){
			h[j]=e[j]=0;
			for(int k=0;k<=lim;k++) h[j]=(h[j]+pre[i-1][k]*suf[i+1][j-k]%mod)%mod,e[j]=(e[j]+pr[i-1][k]*suf[i+1][j-k]%mod+sf[i+1][j-k]*pre[i-1][k]%mod)%mod;
			for(int k=mind[v];k<=maxd[v];k++){
				int x=inv[j+k]*k%mod;
				f[p][k+1]=(f[p][k+1]+x*(h[j]*f[v][k]%mod+e[j]*g[v][k]%mod+h[j]*g[v][k]%mod*(sz[p]-sz[v]-1)%mod)%mod)%mod;
				g[p][k+1]=(g[p][k+1]+x*h[j]%mod*g[v][k]%mod)%mod;
			}
		}
	}
	for(int i=0;i<=(int)s.size();i++) for(int j=0;j<=lim;j++) pre[i][j]=suf[i][j]=pr[i][j]=sf[i][j]=0; 
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		idx=0;
		for(int i=1;i<=n;i++){
			hd[i]=0;
			for(int j=mind[i];j<=maxd[i];j++) f[i][j]=g[i][j]=0;
			mind[i]=maxd[i]=0; 
		}
		cin>>n;
		for(int i=1;i<=n;i++) inv[i]=ksm(i,mod-2);
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v),add(v,u);
		}
		dfs(1,0);
		int ans=0;
		for(int i=mind[1];i<=maxd[1];i++) ans=(ans+f[1][i]%mod)%mod;
		cout<<ans<<"\n";
	}
	return 0;
}

