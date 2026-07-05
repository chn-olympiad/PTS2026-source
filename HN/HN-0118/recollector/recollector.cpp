#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e3+5,mod=998244353;
int dp[N][N],f[N][N],dep[N];
int inv[N],siz[N];
//  dp/f i j 表示 i 节点的重链长度为 j P/E
vector<int>c[N];
int a[N],tp;
int n,x,y,C,kn;
void add(int &x,int b){
	(x+=b)%=mod;
}
int Pow(int a,int b){
	int cnt=1,num=a;
	while(b){
		if(b&1) cnt=cnt*num%mod;
		num=num*num%mod;
		b>>=1;
	}
	return cnt;
}
int qp[N][N],qe[N][N],qc[N];
int hp[N][N],he[N][N],hc[N];
int lp[N],le[N];
void work2(int id){
	int u=a[id],cnt=0;
	for(int i=0;i<=qc[id-1];i++)
		for(int j=0;j<=hc[id+1];j++){
			int P=qp[id-1][i]*hp[id+1][j]%mod;
			add(lp[i+j],P);
			add(le[i+j],P*(qe[id-1][i]+he[id+1][j]));
		}
	for(int j=0;j<=qc[id-1]+hc[id+1];j++)
		(le[j]*=Pow(lp[j],mod-2))%=mod;
	
	
		if(kn==0){
		cout<<qc[id-1]<<' '<<hc[id+1]<<'\n';
		for(int j=0;j<=qc[id-1]+hc[id+1];j++){cout<<lp[j]<<' ';}cout<<'\n';
		}

	for(int i=0;i<=dep[u];i++)
		for(int j=0;j<=qc[id-1]+hc[id+1];j++){
			int P=dp[u][i]*lp[j]%mod*(i*inv[i+j]%mod)%mod;
			if(P==0) continue;
 			add(dp[kn][i+1],P);
 			add(f[kn][i+1],P*(siz[kn]-siz[u]-1+le[j]+f[u][i])%mod);
		}

	for(int i=0;i<=qc[id-1]+hc[id+1];i++)
		lp[i]=le[i]=0;
}
void solve(){
	qp[0][0]=1;qe[0][0]=0;qc[0]=0;

	for(int i=1;i<=tp;i++){
		int u=a[i];
		for(int k=0;k<=dep[u];k++){
			for(int j=0;j<=qc[i-1];j++){
				int P=qp[i-1][j]*dp[u][k]%mod;
				add(qp[i][j+k],P);
				add(qe[i][j+k],(qe[i-1][j]+f[u][k])*P);
			}
		}
		qc[i]=qc[i-1]+dep[u];
		for(int j=0;j<=qc[i];j++)
			(qe[i][j]*=Pow(qp[i][j],mod-2))%=mod;
	
		
	}
	hp[tp+1][0]=1;he[tp+1][0]=0;hc[tp+1]=0;
	for(int i=tp;i>=1;i--){
		int u=a[i];
		for(int k=0;k<=dep[u];k++)
			for(int j=0;j<=hc[i+1];j++){
				int P=hp[i+1][j]*dp[u][k]%mod;
				add(hp[i][j+k],P);
				add(he[i][j+k],(he[i+1][j]+f[u][k])*P);
			}
		hc[i]=hc[i+1]+dep[u];
		for(int j=0;j<=hc[i];j++)
			(he[i][j]*=Pow(hp[i][j],mod-2))%=mod;
	
	}
	for(int i=1;i<=tp;i++)
		work2(i);

	for(int i=0;i<=tp+1;i++)
		for(int j=0;j<=qc[tp];j++)
			qp[i][j]=hp[i][j]=qe[i][j]=he[i][j]=0;
}
void dfs(int u,int fa){
	siz[u]=dep[u]=1;
	for(int i=0;i<c[u].size();i++){
		int v=c[u][i];
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		dep[u]=max(dep[u],dep[v]+1);
	}
	tp=0;kn=u;
	for(int i=0;i<c[u].size();i++){
		int v=c[u][i];
		if(v==fa) continue;
		a[++tp]=v;
	}
	if(tp!=0)
		solve();
	else dp[u][1]=1;
	for(int i=1;i<=dep[u];i++)
		(f[u][i]*=Pow(dp[u][i],mod-2))%=mod;
}
void work(){
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>x>>y;
		c[x].push_back(y);
		c[y].push_back(x);
	}
	dfs(1,0);
	int ans=0;
	for(int i=1;i<=n;i++){
		add(ans,f[1][i]*dp[1][i]);		
	}

	cout<<ans<<'\n';
	
	for(int i=1;i<=n;i++){
		c[i].clear();
		for(int j=0;j<=dep[i];j++){
			dp[i][j]=f[i][j]=0;
		}
	}
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T;
	for(int i=1;i<=1500;i++){
		inv[i]=Pow(i,mod-2);
	}


	cin>>C>>T;
	while(T--){
		work();
	}
	return 0;
}
/*
20/117
40/399
*/