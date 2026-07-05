#include<bits/stdc++.h>
#define N 5005
#define ll long long
#define mod 998244353
using namespace std;
template<typename T> void read(T &x){
	x=0;int f=0;char c=getchar();
	for(;c<'0'||c>'9';c=getchar()) f=(c=='-');
	for(;c>='0'&&c<='9';c=getchar()) x=x*10+c-'0';
	if(f) x=-x;
}
int ty,T,n;
vector<int> ver[N];
int siz[N];
ll dp[N][N],dp2[N][N];
ll tmp[N],tmp2[N];
ll ans;
ll inv[N];
ll qmi(ll a,ll b){
	ll ans=1;
	for(;b;b>>=1,a=a*a%mod) if(b&1) ans=ans*a%mod;
	return ans;
}

void dfs(int x,int p){
	memset(dp[x],0,sizeof(dp[x]));
	siz[x]=0;
	for(int i=0;i<ver[x].size();i++){
		int y=ver[x][i];
		if(y==p){
			swap(ver[x][i],ver[x].back());
			ver[x].pop_back();
			i--;
			continue;
		}
		dfs(y,x);
	}
	if(!ver[x].size()){
		dp[x][1]=1;
		siz[x]=1;
		return;
	}
	dp2[0][0]=1;
	for(int i=0;i<ver[x].size();i++){
		int y=ver[x][i];
		memset(dp2[i+1],0,sizeof(dp2[i+1])); 
		for(int j=0;j<=siz[x];j++){
			for(int k=1;k<=siz[y];k++){
				dp2[i+1][j+k]=(dp2[i+1][j+k]+dp2[i][j]*dp[y][k])%mod;
			}
		}
		siz[x]+=siz[y];
	}
	for(int i=0;i<=siz[x];i++) tmp[i]=inv[i];
	int sz=siz[x];
	siz[x]++;
	for(int i=ver[x].size()-1;i>=0;i--){
		int y=ver[x][i];
		sz-=siz[y];
		memset(tmp2,0,sizeof(tmp2));
		for(int j=0;j<=sz;j++){
			for(int k=1;k<=siz[y];k++){
				ll pr=tmp[j+k]*dp2[i][j]%mod*dp[y][k]%mod*k%mod;
				tmp2[j]=(tmp2[j]+tmp[j+k]*dp[y][k])%mod;
				dp[x][k+1]=(dp[x][k+1]+pr)%mod;
				ans=(ans+pr*(siz[x]-1-siz[y]))%mod;
			}
		}
		memcpy(tmp,tmp2,sizeof(tmp));
	}
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	read(ty),read(T);
	while(T--){
		read(n);
		for(int i=1;i<n;i++){
			int x,y;
			read(x),read(y);
			ver[x].push_back(y);
			ver[y].push_back(x);
		}
		for(int i=1;i<=n;i++) inv[i]=qmi(i,mod-2);
		ans=0;
		dfs(1,0);
		cout<<ans<<"\n";
		for(int i=1;i<=n;i++) ver[i].clear();
	}
	return 0;
}
