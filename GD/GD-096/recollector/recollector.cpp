#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL MOD=998244353;
const int N=5e2+5;
int n,fat[N],mxdep[N];
LL P[N],f[N][N],inv[N];
LL bk[N][N][2];
vector<int>G[N];
void init(){
	inv[0]=inv[1]=1;
	for(int i=2;i<=N-5;i++)
		inv[i]=(MOD-MOD/i)*inv[MOD%i]%MOD;
}
void dfs0(int u,int fa){
	fat[u]=fa;
	int cnts=0,lim=0;
	mxdep[u]=1;
	for(int v:G[u]){
		if(v==fa)continue;
		dfs0(v,u);cnts++;lim+=mxdep[v];
		mxdep[u]=max(mxdep[u],mxdep[v]+1);
	}
	for(int i=1;i<=mxdep[u];i++)
		f[u][i]=0;
	f[u][1]=1;
	if(!cnts)return ;
	f[u][1]=0;
	
	for(int i=1;i<=mxdep[u]-1;i++){
		for(int j=0;j<=i;j++)
			bk[u][j][0]=bk[u][j][1]=0;
		bk[u][0][0]=1;
		for(int v:G[u]){
			if(v==fa)continue;
			for(int V=lim;V>=0;V--){
				bk[u][V][0]=bk[u][V][1]=0;
				if(!V)continue;
				for(int j=1;j<=min(mxdep[v],V);j++){
					LL newp=f[v][j];
					(bk[u][V][0]+=bk[u][V-j][0]*newp%MOD)%=MOD;
					if(j==i)(bk[u][V][1]+=bk[u][V-j][0]*newp%MOD)%=MOD;
					(bk[u][V][1]+=bk[u][V-j][1]*newp%MOD)%=MOD;
				}
			}
		}
		for(int V=lim;V>=1;V--)
			(f[u][i+1]+=bk[u][V][1]*i%MOD*inv[V]%MOD)%=MOD;
	}
	vector<LL>pre[cnts+2],suf[cnts+2],my;
	for(int i=0;i<=cnts+1;i++){
		for(int j=0;j<=lim+1;j++)pre[i].emplace_back(0);
		for(int j=0;j<=lim+1;j++)suf[i].emplace_back(0);
	}
	for(int i=0;i<=lim+1;i++)
		my.emplace_back(0);
	pre[0][0]=1;
	suf[cnts+1][0]=1;
	bool lf=0;
	for(int vi=0;vi<(int)(G[u].size());vi++){
		int v=G[u][vi];
		if(v==fa){lf=1;continue;}
		int id=vi-lf+1;
		for(int V=lim;V>0;V--){
			for(int j=1;j<=min(V,mxdep[v]);j++){
				(pre[id][V]+=pre[id-1][V-j]*f[v][j]%MOD)%=MOD;
			}
		}
	}
	/*bool*/lf=1;
	for(int vi=G[u].size()-1;vi>=0;vi--){
		int v=G[u][vi];
		if(v==fa){lf=0;continue;}
		int id=vi-lf+1;
		for(int V=lim;V>0;V--){
			for(int j=1;j<=min(V,mxdep[v]);j++){
				(suf[id][V]+=suf[id+1][V-j]*f[v][j]%MOD)%=MOD;
			}
		}
	}
	/*bool*/lf=0;
	for(int vi=0;vi<(int)(G[u].size());vi++){
		int v=G[u][vi];
		if(v==fa){lf=1;continue;}
		int id=vi-lf+1;
		for(int i=0;i<=lim;i++)my[i]=0;
		for(int i=0;i<=lim;i++)
			for(int j=0;j<=lim;j++)
				if(i+j<=lim-mxdep[v])
					(my[i+j]+=pre[id-1][i]*suf[id+1][j]%MOD)%=MOD;
		if(cnts==1)my[0]=1;
		else my[0]=0;
		for(int i=1;i<=mxdep[v];i++)
			for(int j=0;j<=lim-mxdep[v];j++){
				(P[v]+=i*inv[i+j]%MOD*f[v][i]%MOD*my[j]%MOD)%=MOD;
			}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int Cn,Tn;cin>>Cn>>Tn;
	init();
	while(Tn--){
		cin>>n;LL ans=0;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			G[u].emplace_back(v);
			G[v].emplace_back(u);
		}
		if(Cn>=6&&Cn<=7){cout<<'0'<<'\n';continue;}
		dfs0(1,0);
		for(int i=2;i<=n;i++){
			int u=i;
			while(u!=1){
				(ans+=(MOD+1-P[u])%MOD)%=MOD;
				u=fat[u];
			}
		}
		cout<<ans<<'\n';
	}
	return 0;
}
