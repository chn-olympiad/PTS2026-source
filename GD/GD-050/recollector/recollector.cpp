#include<bits/stdc++.h>

#define fr(i,l,r) for(int i=(l);i<=(r);i++)
#define fo(i,l,r) for(int i=(l);i<(r);i++)
#define fd(i,r,l) for(int i=(r);i>=(l);i--)

#define LL long long
#define uLL unsigned LL

#define VI vector<int>
#define pub push_back
#define pob pop_back

#define PI pair<int,int>
#define fir first
#define sec second

#define gc() getchar()
#define putc(x) putchar(x)
namespace IO{
	char ch;bool f;
	template<typename I>void read(I &x){
		for(ch=gc(),f=0;ch<'0'||ch>'9';ch=gc())if(ch=='-')f=1;
		for(x=0;ch>='0'&&ch<='9';ch=gc())x=x*10+(int)(ch-'0');
		if(f)x=-x;
		return;
	}
	char stk[65];int stk1;
	template<typename I>void write(I x){
		if(x<0)putc('-'),x=-x;
		stk1=0;
		do stk[stk1++]=x%10+'0';while(x/=10);
		while(stk1)putc(stk[--stk1]);
		return;
	}
}
using IO::read;using IO::write;

using namespace std;

int Tid;

const int N=5005,mod=998244353;

int qpow(int x,int y){
	int ans=1;
	while(y>0){
		if(y&1)ans=1ll*ans*x%mod;
		x=1ll*x*x%mod;y>>=1;
	}
	return ans;
}
int fac[N],inv[N];

int n;
VI nxt[N];
int Ans;

int dp[N][N],mx[N],sz[N];
int p[N],p1,pmx[N],smx[N];
int pr[N][N],sf[N][N],g[N];
void dfs(int x,int fa){
	sz[x]=1;mx[x]=1;
	for(int y:nxt[x]){
		if(y==fa)continue;
		dfs(y,x);
		sz[x]+=sz[y];
		mx[x]=max(mx[x],mx[y]+1);
	}
	(Ans+=sz[x])%=mod;
	
	if(mx[x]==1){
		dp[x][1]=1;
		return;
	}
	
	p1=0;
	for(int y:nxt[x]){
		if(y==fa)continue;
		p[++p1]=y;
	}
	
	pmx[0]=0;
	pr[0][0]=1;
	fr(_,1,p1){
		int y=p[_];
		fr(i,0,pmx[_-1])fr(j,0,mx[y]){
			(pr[_][i+j]+=1ll*pr[_-1][i]*dp[y][j]%mod)%=mod;
		}
		pmx[_]=pmx[_-1]+mx[y];
	}
	
	smx[p1+1]=0;
	sf[p1+1][0]=1;
	fd(_,p1,1){
		int y=p[_];
		fr(i,0,smx[_+1])fr(j,0,mx[y]){
			(sf[_][i+j]+=1ll*sf[_+1][i]*dp[y][j]%mod)%=mod;
		}
		smx[_]=smx[_+1]+mx[y];
	}
	
	fr(_,1,p1){
		int y=p[_];
		fr(i,0,pmx[_-1]){
			if(pr[_-1][i]==0)continue;
			fr(j,0,smx[_+1]){
				(g[i+j]+=1ll*pr[_-1][i]*sf[_+1][j]%mod)%=mod;
			}
		}
		fr(i,0,pmx[_-1]+smx[_+1]){
			fr(j,1,mx[y]){
				int tmp=1ll*g[i]*dp[y][j]%mod*j%mod*inv[i+j]%mod;
				(Ans-=1ll*tmp*sz[y]%mod)%=mod;
				(dp[x][j+1]+=tmp)%=mod;
			}
			g[i]=0;
		}
	}
	fr(_,0,p1+1){
		fr(i,0,pmx[_]){
			pr[_][i]=0;
		}
		fr(j,0,smx[_]){
			sf[_][j]=0;
		}
	}
	
	return;
}

void Main(){
	
	fr(i,1,n){
		nxt[i].clear();
		fr(j,0,mx[i]){
			dp[i][j]=0;
		}
	}
	Ans=0;
	
	read(n);
	fr(i,1,n-1){
		int x,y;
		read(x);read(y);
		nxt[x].pub(y);
		nxt[y].pub(x);
	}
	
	dfs(1,0);
	
	write(((Ans-n)%mod+mod)%mod);
	putc('\n');
	
	return;
}

int main(){
	
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	n=5000;fac[0]=1;
	fr(i,1,n)fac[i]=1ll*fac[i-1]*i%mod;
	inv[n]=qpow(fac[n],mod-2);
	fd(i,n,1)inv[i-1]=1ll*inv[i]*i%mod;
	fr(i,1,n)inv[i]=1ll*inv[i]*fac[i-1]%mod;
	
	read(Tid);
	
	int Test=1;
	read(Test);
	while(Test--)Main();
	
	return 0;
}
