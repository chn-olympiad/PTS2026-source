#include<bits/stdc++.h> //8pts
using namespace std;
const int N=1.5e3+5,P=998244353;
vector<int>b[N];
int vi[N],sz[N];
long long ny[N],dp[2][N][N],ndp[2][N][N],Ndp[2][N][N];
long long qpow(long long x,long long y){
	if(y==0) return 1;
	if(y==1) return x;
	long long z=qpow(x,y>>1);
	z=z*z%P;
	if(y&1) z=z*x%P;
	return z;
}
void dfs(int x){
	vi[x]=1;
	sz[x]=0;
	int tot=0;
	for(auto i:b[x]){
		if(vi[i]) continue;
		tot++;
		dfs(i);
	}
	ndp[0][0][0]=1;
	ndp[1][0][0]=0;
	for(auto i:b[x]){
		if(vi[i]) continue;
		for(int j=0;j<=sz[x]+sz[i];j++){
			for(int k=0;k<=sz[x]+sz[i];k++){
				Ndp[0][j][k]=0;
				Ndp[1][j][k]=0;
			}
		}
		for(int j=0;j<=sz[x];j++){
			for(int k=0;k<=sz[x];k++){
				for(int l=1;l<=sz[i];l++){
					long long gl=ndp[0][j][k]*dp[0][i][l]%P*j%P*ny[j+l]%P;
					Ndp[0][j+l][k]+=gl;
					Ndp[0][j+l][k]%=P;
					Ndp[1][j+l][k]+=(ndp[1][j][k]+dp[1][i][l]+sz[i])*gl%P;
					Ndp[1][j+l][k]%=P;
					gl=ndp[0][j][k]*dp[0][i][l]%P*l%P*ny[j+l]%P;
					Ndp[0][j+l][l]+=gl;
					Ndp[0][j+l][l]%=P;
					Ndp[1][j+l][l]+=(ndp[1][j][k]+dp[1][i][l]+sz[x])*gl%P;
					Ndp[1][j+l][l]%=P;
				}
			}
		}
		for(int j=0;j<=sz[x]+sz[i];j++){
			for(int k=0;k<=sz[x]+sz[i];k++){
				ndp[0][j][k]=Ndp[0][j][k];
				ndp[1][j][k]=Ndp[1][j][k];
			}
		}
		sz[x]+=sz[i];
	}
	if(tot==0){
		dp[0][x][1]=1;
		dp[1][x][1]=0;
	}
	else{
		for(int j=0;j<=sz[x];j++){
			dp[0][x][j+1]=0;
			dp[1][x][j+1]=0;
		}
		for(int i=0;i<=sz[x];i++){
			for(int j=0;j<=sz[x];j++){
				dp[0][x][j+1]+=ndp[0][i][j];
				dp[0][x][j+1]%=P;
				dp[1][x][j+1]+=ndp[1][i][j];
				dp[1][x][j+1]%=P;
			}
		}
	}
	sz[x]++;
	vi[x]=0;
	return;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		int n;
		cin>>n;
		for(int i=1;i<=n;i++){
			ny[i]=qpow(i,P-2);
			b[i].clear();
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			b[u].push_back(v);
			b[v].push_back(u);
		}
		dfs(1);
		long long fans=0;
		for(int i=1;i<=n;i++){
			fans+=dp[1][1][i];
		}
		fans%=P;
		cout<<fans<<'\n';
	}
}
