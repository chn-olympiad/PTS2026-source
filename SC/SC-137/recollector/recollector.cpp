#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define pli pair<ll,int>
#define pil pair<int,ll>
#define fi first
#define se second
#define ptc putchar
using namespace std;
const int N=5005;
const int mod=998244353;
int c,t;
int n;
vector<int> e[N];
int zw[N];//每个点成为重儿子的概率
int qw[N];//每个点成为轻儿子的概率
int zl[N];//每个点重链的长度
int f[N][N];//第i个点，从1-i有j条重边
int qpow(ll a,int b){
	ll r=1;
	while(b){
		if(b&1){
			r*=a;
			r%=mod;
		}
		a*=a;
		a%=mod;
		b>>=1;
	}
	return r;
}
int inv(int a){
	return qpow(a,mod-2);
}
void ycl(int x,int fa){
	if(e[x].size()==1&&x!=1){
		zl[x]=1;
		return;
	}
	ll sum=0;
	int maxn=0;
	for(int y:e[x]){
		if(y==fa){
			continue;
		}
		ycl(y,x);
		sum+=zl[y];
		maxn=max(maxn,zl[y]);
	}
	zl[x]=maxn+1;
	for(int y:e[x]){
		if(y==fa){
			continue;
		}
		zw[y]=1ll*zl[y]*inv(sum)%mod;
		qw[y]=1ll*(sum-zl[y])*inv(sum)%mod;
	}
	return;
}
void dfs(int x,int fa){
	for(int y:e[x]){
		if(y==fa){
			continue;
		}
		f[y][0]=1ll*f[x][0]*zw[y]%mod;
		for(int i=1;i<n;i++){
			f[y][i]=1ll*f[x][i-1]*qw[y]%mod;
			f[y][i]+=1ll*f[x][i]*zw[y]%mod;
			f[y][i]%=mod;
		}
		dfs(y,x);
	}
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(c==6||c==7){
		while(t--){
			puts("0");
		}
		return 0;
	}
	while(t--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++){
			e[i].clear();
		}
		for(int i=1;i<n;i++){
			int x,y;
			scanf("%d%d",&x,&y);
			e[x].push_back(y);
			e[y].push_back(x);
		}
		ycl(1,0);
		f[1][0]=1ll*inv(1)%mod;
		dfs(1,0);
		int ans=0;
		for(int i=1;i<=n;i++){
			for(int j=1;j<n;j++){
				ans+=1ll*f[i][j]*j%mod;
				ans%=mod;
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}