#include<bits/stdc++.h>
#define FOR(i,l,r) for(int i = l; i<=r; i++)
#define ROF(i,r,l) for(int i = r; i>=l; i--)
#define cmin(x,y) x=min(x,y)
#define cmax(x,y) x=max(x,y)
#define int long long
#define all(x) (x).begin(),(x).end()
using namespace std;
inline int read(){
    int x=0,f=1;
    char c=getchar();
    while(!isdigit(c)){
        if(c=='-')f=-1;
        c=getchar();
    }
    while(isdigit(c)){
        x=x*10+c-48;
        c=getchar();
    }
    return x*f;
}
inline void write(int x){
    if(x<0){
        putchar('-');
        x=-x;
    }
    if(x>9)write(x/10);
    putchar(x%10+48);
}
bool ST;
const int N = 5e3+10,mod=998244353;
vector<int> vc[N];
int dp[N][N],f[N],h[N],sz[N],ans,g[N],cnt[N],inv[N],ff[N];
int fp(int a, int b){
	int res=1;
	while(b){
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	} 
	return res;
} 
void dfs(int x, int fa){
	h[x]=1;
	sz[x]=0;
	cnt[x]=1;
	bool fg=0;
	for(auto y:vc[x]){
		if(y==fa)continue;
		fg=1;
		dfs(y,x);
	}
	memset(f,0,sizeof f);
	f[0]=1;
	for(auto y:vc[x]){
		if(y==fa)continue;
		cmax(h[x],h[y]+1);
		cnt[x]+=cnt[y];
		ROF(j,sz[x],0){
			FOR(i,1,h[y]){
				(f[j+i]+=f[j]*dp[y][i]%mod)%=mod;
			}
			f[j]=0;
		}
		sz[x]+=h[y];
	}
	if(fg){
		for(auto y:vc[x]){
			if(y==fa)continue;
			ROF(i,sz[x],0)ff[i]=f[i];
			int iv=fp(dp[y][h[y]],mod-2);
			ROF(i,sz[x],h[y]){
				g[i-h[y]] = f[i]*iv%mod;
				FOR(j,1,h[y])(f[i-h[y]+j]-=dp[y][j]*g[i-h[y]]%mod)%=mod;
			}
			ROF(i,sz[x],0)f[i]=ff[i];
			int sum=0;
			FOR(j,0,sz[x]-h[y]){
				FOR(i,1,h[y]){
					(sum += dp[y][i]*i%mod*inv[j+i]%mod*g[j]%mod)%=mod;
					(dp[x][i+1]+=dp[y][i]*i%mod*inv[j+i]%mod*g[j]%mod)%=mod;
				}
			}
			(ans += (cnt[x]-1-cnt[y])*sum%mod)%=mod;
			FOR(j,0,sz[x]-h[y])g[j]=0;
		}
	}else{
		dp[x][1] = 1;
	}
}
void solve(){
	int n = read();
	
	// clear 
	FOR(i,1,n){
		FOR(j,1,h[i])dp[i][j]=0;
		vc[i].clear();
	}
	ans=0;
	
	int u,v;
	FOR(i,1,n-1){
		u=read(),v=read();
		vc[u].push_back(v);
		vc[v].push_back(u);
	} 
	dfs(1,1);
	cout << (ans+mod)%mod<<"\n";
}
bool ED;
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
	int c = read(),t=read();
	FOR(i,1,N-1)inv[i]=fp(i,mod-2);
	while(t--)solve();
    return 0;
}

// g++ X.cpp -o X -std=c++14 -O2 -Wall

