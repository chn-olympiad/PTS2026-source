#include<bits/stdc++.h>
using namespace std;

#define Fre(a) freopen(a".in","r",stdin);freopen(a".out","w",stdout);

typedef long long ll;

const int N=5010,MOD=998244353;

int n;
int to[N<<1],ne[N<<1],h[N],idx;
int f[N][N],f2[N][N],g[N],g2[N],t[N],t2[N],tt[N],tt2[N];
int sz[N],inv[N],HH[N];

void add(int &a,int b){(a+=b)>=MOD?a-=MOD:0;}
int pls(int a,int b){return add(a,b),a;}
void ad(int a,int b){to[++idx]=b,ne[idx]=h[a],h[a]=idx;}
int qmi(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=(ll)res*a%MOD;
		a=(ll)a*a%MOD;
		b>>=1;
	}
	return res;
}
void dfs(int u,int fa){
	vector<int> s;
	HH[u]=sz[u]=1;
	for(int i=h[u];i;i=ne[i]){
		int v=to[i];
		if(v==fa) continue;
		dfs(v,u);
		sz[u]+=sz[v];
		HH[u]=max(HH[u],HH[v]+1);
		s.emplace_back(v);
	}
	int cnt=s.size(),sum=0;
	g[0]=0,g2[0]=1;
	for(int i=0;i<cnt;++i){
		int v=s[i];
		for(int j=0;j<=sum;++j)
			for(int k=1;k<=HH[v];++k)
				add(t[j+k],((ll)g[j]*f2[v][k]+(ll)g2[j]*(f[v][k]+(ll)sz[v]*f2[v][k]%MOD))%MOD),add(t2[j+k],(ll)g2[j]*f2[v][k]%MOD);
		sum+=HH[v];
		for(int j=0;j<=sum;++j) g[j]=t[j],g2[j]=t2[j],t[j]=t2[j]=0;
	}
	for(int i=0;i<=sz[u];++i) f[u][i]=f2[u][i]=0;
	int s2=0;
//	printf("%d %d %d:\n",s2,sum,u);for(int i=0;i<=sz[u];++i) printf("%d %d\n",f[u][i],f2[u][i]);
	for(int i=0;i<cnt;++i){
		int v=s[i];
		sum-=HH[v];
//		for(int j=0;j<=s2;++j)
//			for(int k=0;k<=sum;++k)
//				add(t[j+k],((ll)g[0][i][j]*g2[1][i+1][k]+(ll)g2[0][i][j]*g[1][i+1][k])%MOD),add(t2[j+k],(ll)g2[0][i][j]*g2[1][i+1][k]%MOD);
		int mx=HH[v];
		for(int j=mx;j<=s2+sum+HH[v];++j) tt[j]=g[j],tt2[j]=g2[j];
//		printf("%d %d:\n",u,v);
		for(int j=s2+sum;~j;--j){
			int tinv=qmi(f2[v][mx],MOD-2);
			t2[j]=(ll)tt2[j+mx]*tinv%MOD;
			t[j]=(ll)pls(tt[j+mx],MOD-(ll)t2[j]*(f[v][mx]+(ll)sz[v]*f2[v][mx]%MOD)%MOD)*tinv%MOD;
			for(int k=0;k<=mx;++k) add(tt2[j+k],MOD-(ll)t2[j]*f2[v][k]%MOD),add(tt[j+k],MOD-((ll)t2[j]*(f[v][k]+(ll)sz[v]*f2[v][k]%MOD)+(ll)t[j]*f2[v][k])%MOD);
//			printf("%d %d %d\n",j,t[j],t2[j]);
		}
		for(int j=1;j<=HH[v];++j){
			for(int k=0;k<=(s2+sum);++k){
				int p=(ll)j*inv[j+k]%MOD;
				add(f[u][j+1],((ll)f[v][j]*t2[k]+(ll)f2[v][j]*t[k])%MOD*p%MOD);
				add(f2[u][j+1],(ll)f2[v][j]*t2[k]%MOD*p%MOD);
			}
		}
		for(int j=0;j<=sum+s2;++j) t[j]=t2[j]=0;     
		s2+=HH[v];
	}
	if(!cnt){
		f[u][1]=0;
		f2[u][1]=1;
	}
//	printf("%d %d %d:\n",s2,sum,u);for(int i=0;i<=sz[u];++i) printf("%d %d\n",f[u][i],f2[u][i]);
}
void work(){
	idx=0;
	scanf("%d",&n);
	for(int i=1;i<=n;++i) h[i]=0,inv[i]=qmi(i,MOD-2);
	for(int i=1,u,v;i<n;++i) scanf("%d%d",&u,&v),ad(u,v),ad(v,u); 
	dfs(1,0);
	int res=0;
	for(int i=1;i<=n;++i) add(res,f[1][i]);
	printf("%d\n",res);
}
int main(){
	Fre("recollector");
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--) work();
	return 0;
}