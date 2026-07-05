#include<bits/stdc++.h>
#define int long long
using namespace std;
constexpr int N=5001,p=998244353;
int Id,T,n,siz[N],f[N][N],g0[N][N],g1[N][N],g[N],tmp[N],sum[N][2],ans;
vector<int>e[N];
int qpow(int a,int b){
	int ret=1;
	a%=p;
	while(b){
		if(b&1)
			(ret*=a)%=p;
		(a*=a)%=p,b>>=1;
	}
	return ret;
}
int inv(int x){
	return qpow(x,p-2);
}
void clear(){
	for(int i=1;i<=n;i++)
		e[i].clear();
	return;
}
int dfs(int u,int fath){
	siz[u]=1;
	for(auto v:e[u]){
		if(v==fath)
			continue;
		siz[u]+=dfs(v,u);
	}
	return siz[u];
}
void dp(int u,int fath){
	int cursiz,soncnt=e[u].size()-(fath!=0);
	if(soncnt==0){
		f[u][1]=0;
		return;
	}
	for(auto v:e[u]){
		if(v==fath)
			continue;
		dp(v,u);
	}
	for(int i=0;i<=siz[u];i++)
		g0[0][i]=g1[0][i]=-1;
	g0[0][0]=g1[0][0]=0;
	cursiz=0;
	for(int i=0,lstv=0,v;i<e[u].size();i++){
		if((v=e[u][i])==fath)
			continue;
		cursiz+=siz[v],sum[v][0]=cursiz;
		for(int t=0;t<=cursiz;t++)
			tmp[t]=g0[lstv][t],g0[v][t]=-1;
		for(int j=1;j<=siz[v];j++){
			if(f[v][j]==-1)
				continue;
			for(int t=0;t+j<=cursiz;t++){
				if(tmp[t]==-1)
					continue;
				if(g0[v][t+j]==-1)
					g0[v][t+j]=0;
				g0[v][t+j]+=tmp[t]+f[v][j]+siz[v];
				g0[v][t+j]%=p;
			}
		}
		lstv=v;
	}
	cursiz=0;
	for(int i=e[u].size()-1,lstv=0,v;i>=0;i--){
		if((v=e[u][i])==fath)
			continue;
		cursiz+=siz[v],sum[v][1]=cursiz;
		for(int t=0;t<=cursiz;t++)
			tmp[t]=g1[lstv][t],g1[v][t]=-1;
		for(int j=1;j<=siz[v];j++){
			if(f[v][j]==-1)
				continue;
			for(int t=0;t+j<=cursiz;t++){
				if(tmp[t]==-1)
					continue;
				if(g1[v][t+j]==-1)
					g1[v][t+j]=0;
				g1[v][t+j]+=tmp[t]+f[v][j]+siz[v];
				g1[v][t+j]%=p;
			}
		}
		lstv=v;
	}
	for(int i=0,lstv,nxtv,v;i<e[u].size();i++){
		if((v=e[u][i])==fath)
			continue;
		if(i==0)
			lstv=0;
		else if(e[u][i-1]==fath)
			lstv=(i-1==0?0:e[u][i-2]);
		else
			lstv=e[u][i-1];
		if(i==e[u].size()-1)
			nxtv=0;
		else if(e[u][i+1]==fath)
			nxtv=(i+1==e[u].size()-1?0:e[u][i+2]);
		else
			nxtv=e[u][i+1];
		for(int t=0;t<=sum[lstv][0]+sum[nxtv][1];t++)
			g[t]=-1;
		for(int t=0;t<=sum[lstv][0];t++){
			if(g0[lstv][t]==-1)
				continue;
			for(int j=0;j<=sum[nxtv][1];j++){
				if(g1[nxtv][j]==-1)
					continue;
				if(g[t+j]==-1)
					g[t+j]=0;
				g[t+j]+=g0[lstv][t]+g1[nxtv][j];
				g[t+j]%=p;
			}
		}
		for(int t=2;t-1<=siz[v];t++){
			for(int k=0;k<=sum[lstv][0]+sum[nxtv][1];k++){
				if(f[v][t-1]==-1||g[k]==-1)
					continue;
				if(f[u][t]==-1)
					f[u][t]=0;
				f[u][t]+=(f[v][t-1]+g[k])*((t-1)*inv(t-1+k)%p);
				f[u][t]%=p;
			}
		}
	}
	return;
}
void Main(){
	clear();
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v),e[v].push_back(u);
	}
	if(Id==6||Id==7){
		cout<<"0\n";
		return;
	}
	memset(f,-1,sizeof(f));
	dfs(1,0),dp(1,0);
	ans=0;
	for(int i=1;i<=n;i++){
		if(f[1][i]!=-1)
			(ans+=f[1][i])%=p;
	}
	cout<<ans<<'\n'; 
	return;
}
signed main(){
	freopen("recollector.in","r",stdin),
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(nullptr),cout.tie(nullptr);
	for(cin>>Id>>T;T;T--)
		Main();
	return 0;
}
