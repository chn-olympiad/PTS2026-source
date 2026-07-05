// gotta lock in

#include<bits/stdc++.h>
#define F(i,x,y) for (int i=(x);i<=(y);i++)
#define R(i,x,y) for (int i=(x);i>=(y);i--)
#define ll long long
#define iosoptim ios::sync_with_stdio (0); cin.tie (0);
using namespace std;

const int N=5005,mod=998244353;
int n,h[N],dp[N][N],res[N],fr[N][N];
vector<int> g[N];
int tmp[N],sum[N];
int qpow (int x,int y) {
	int a=1,u=x;
	while (y) {
		if (y&1) a=1ll*a*u%mod;
		u=1ll*u*u%mod;
		y>>=1;
	}
	return a;
}
void dfs (int x,int fa) {
	h[x]=1;
	for (int i:g[x]) {
		if (i==fa) continue;
		dfs (i,x);
		h[x]=max(h[x],h[i]+1);
	}
	if (g[x].size()==bool(fa)) {
		dp[x][1]=1;
		return;
	}
	int d=g[x].size();
	int s=0;
	sum[0]=1;
	F(i,1,d) {
		int u=g[x][i-1];
		if (u==fa) continue;
		F(j,0,s) {
			F(k,0,h[u]) tmp[j+k]=(tmp[j+k]+1ll*sum[j]*dp[u][k])%mod;
		}
		s+=h[u];
		F(j,0,s) {
			sum[j]=tmp[j];
			tmp[j]=0;
		}
	}
	F(i,1,d) {
		int u=g[x][i-1];
		if (u==fa) continue;
		int b=-1;
		F(j,0,h[u]) {
			if (dp[u][j]) {
				b=j;
				break;
			}
		}
		if (b==-1) continue;
		int inv=qpow (dp[u][b],mod-2);
		F(j,0,s-h[u]) {
			int cur=sum[j+b];
			F(k,b+1,min(h[u],b+j)) cur=(cur+mod-1ll*tmp[j+b-k]*dp[u][k]%mod)%mod;
			tmp[j]=1ll*cur*inv%mod;
		}
		F(j,0,s-h[u]) {
			F(k,1,h[u]) {
				int prob=1ll*tmp[j]*dp[u][k]%mod*fr[k][j+k]%mod;
				dp[x][k+1]=(dp[x][k+1]+prob)%mod;
				res[u]=(res[u]+prob)%mod;
			}
		}
		F(j,0,s-h[u]) tmp[j]=0;
	}
	F(i,0,s) sum[i]=0;
}
int ans[N];
void dfs2 (int x,int f) {
	if (f) ans[x]=(ans[f]+mod+1-res[x])%mod;
	for (int i:g[x]) {
		if (i==f) continue;
		dfs2 (i,x);
	}
}
void solve () {
	cin>>n;
	int x,y;
	F(i,1,n) {
		int den=qpow (i,mod-2);
		F(j,0,n) fr[j][i]=1ll*j*den%mod;
	}
	F(i,1,n-1) {
		cin>>x>>y;
		g[x].push_back (y);
		g[y].push_back (x);
	}
	dfs (1,0);
	dfs2 (1,0);
	int tot=0;
	F(i,1,n) tot=(tot+ans[i])%mod;
	cout<<tot<<"\n";
}
void cleanup () {
	F(i,1,n) {
		g[i].clear ();
		h[i]=0;
		res[i]=ans[i]=0;
		F(j,0,n) dp[i][j]=0;
	}
}
int main () {
	freopen ("recollector.in","r",stdin);
	freopen ("recollector.out","w",stdout);
	iosoptim
	int testid,testcases;
	cin>>testid>>testcases;
	while (testcases--) {
		solve ();
		cleanup ();
	}
}