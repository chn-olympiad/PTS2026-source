#include<algorithm>
#include<stdio.h>
#define ll long long
#define N 5005

using namespace std;

ll rd() {
	char c=getchar(); ll x=0, y=1;
	while(!(c >= '0' && c <= '9' || c == '-')) c=getchar();
	if(c == '-') y=-1, c=getchar();
	while(c >= '0' && c <= '9') x=x*10+c-'0', c=getchar();
	return x*y;
}

const ll mod=998244353;
ll fp(ll x, ll y=mod-2) {
	ll ans=1;
	for(; y; y>>=1) {
		if(y&1) ans=ans*x%mod;
		x=x*x%mod;
	}
	return ans;
}
int C, T;
int n;
int head[N], to[N<<1], nex[N<<1], m1;
void add(int u, int v) {to[++m1]=v, nex[m1]=head[u], head[u]=m1;}

ll f[N][N]; int mx[N], mn[N], siz[N];
ll f1[N][N], f2[N][N], f3[N];
ll iv[N];
int fl1[N], fr1[N];
int fl2[N], fr2[N];
int lis[N], n1;
ll answer;
void dfs(int now, int last) {
	mx[now]=1, mn[now]=1e9, siz[now]=1;
	for(int i=head[now]; i; i=nex[i]) {
		int st=to[i]; if(st == last) continue;
		dfs(st, now);
		siz[now]+=siz[st];
		mx[now]=max(mx[now], mx[st]+1);
		mn[now]=min(mn[now], mn[st]+1);
	}
//	printf("%d\n", now);
	n1=0;
	int L=0, R=0;
	f1[0][0]=1;
	for(int i=head[now]; i; i=nex[i]) {
		int st=to[i]; if(st == last) continue;
		lis[++n1]=st;
		for(int j=0; j<=n; j++) f1[n1][j]=0;
		for(int j=L; j<=R; j++) {
			for(int k=mn[st]; k<=mx[st]; k++) f1[n1][j+k]=(f1[n1][j+k]+f1[n1-1][j]*f[st][k]%mod)%mod;
		}
		R+=mx[st], L+=mn[st];
		fl1[n1]=L, fr1[n1]=R;
	}	
	f2[0][0]=1;
	int L1=0, R1=0;
	for(int i=1; i<=n1; i++) {
		int st=lis[n1-i+1];
		for(int j=0; j<=n; j++) f2[i][j]=0;
		for(int j=L1; j<=R1; j++) {
			for(int k=mn[st]; k<=mx[st]; k++) f2[i][j+k]=(f2[i][j+k]+f2[i-1][j]*f[st][k]%mod)%mod;
		}
		R1+=mx[st], L1+=mn[st];
		fl2[i]=L1, fr2[i]=R1;
//		printf("f2 %d\n", i);
//		for(int j=0; j<=n; j++) printf("%lld ", f2[i][j]); printf("\n");
	}
	
	if(!n1) f[now][1]=1, mn[now]=1;
	for(int i=1; i<=n1; i++) {
		int st=lis[i];
		for(int j=0; j<=n; j++) f3[j]=0;
		for(int j=fl1[i-1]; j<=fr1[i-1]; j++) {
			for(int k=fl2[n1-i]; k<=fr2[n1-i]; k++) {
				if(f1[i-1][j] && f2[n1-i][k]) 
					f3[j+k]=(f3[j+k]+f1[i-1][j]*f2[n1-i][k]%mod)%mod;
			}
		}
//		printf("f3 %d\n", i);
//		for(int j=0; j<=n; j++) printf("%lld ", f3[j]); printf("\n");
		ll all=0;
		for(int j=mn[st]+1; j<=mx[st]+1; j++) {
			for(int k=fl1[i-1]+fl2[n1-i]; k<=fr1[i-1]+fr2[n1-i]; k++) {
				f[now][j]=(f[now][j]+f[st][j-1]*f3[k]%mod*(j-1)%mod*iv[j+k-1]%mod)%mod;
				all=(all+f[st][j-1]*f3[k]%mod*(j-1)%mod*iv[j+k-1]%mod)%mod;
			}	
		}
		answer=(answer+(1-all+mod)%mod*siz[st]%mod)%mod;
	}
//	for(int j=1; j<=n; j++) printf("%lld ", f[now][j]); printf("\n");
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	C=rd(), T=rd();
	for(int i=0; i<N; i++) iv[i]=fp(i);
	while(T--) {
		n=rd();
		for(int i=1; i<=n; i++) head[i]=0; m1=0;
		for(int i=1; i<n; i++) {
			int u=rd(), v=rd();
			add(u, v), add(v, u);
		}
		answer=0;
		dfs(1, 0);
		for(int i=0; i<=n; i++) for(int j=0; j<=n; j++) f[i][j]=0, f1[i][j]=0, f2[i][j]=0;
		printf("%lld\n", answer);
	}
	return 0;
}
