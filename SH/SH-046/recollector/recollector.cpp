#include<bits/stdc++.h>
using namespace std;
#define N 5004
#define ll long long
#define mod 998244353
ll qpow(ll a,ll b){
	ll r=1;
	while(b)(b&1)&&(r=r*a%mod),a=a*a%mod,b>>=1;
	return r;
}
#define inv(x) (qpow(x,mod-2))
ll iv[N];
int tid,T;
int n;
vector<int> v[N];
int fa[N];ll siz[N];
void precalc(int p,int f){
	fa[p]=f,siz[p]=1;
	for(int i:v[p])if(i!=f)precalc(i,p),siz[p]+=siz[i];
}
ll pc[N][N],pe[N][N];
ll ps[N][N],ps2[N],co[N];
int deg[N];
void dfs(int p){
	if((v[p].size()==1)&&fa[p]){pc[p][0]=0,pc[p][1]=1;deg[p]=1;return;}
	ps[p][0]=1;
	for(int i=1;i<=siz[p];++i)ps[p][i]=0;
	int sm=0;
	for(int i:v[p])if(i!=fa[p]){
		dfs(i);
		for(int j=0;j<=sm;++j)for(int k=0;k<=deg[i];++k)
			ps2[j+k]=(ps2[j+k]+ps[p][j]*pc[i][k])%mod;
		sm+=deg[i];
		for(int j=0;j<=sm;++j)ps[p][j]=ps2[j],ps2[j]=0;
	}
	
	for(int i:v[p])if(i!=fa[p]){
		for(int j=0;j<=sm;++j)ps2[j]=ps[p][j];
		ll ivs=inv(pc[i][deg[i]]);
		for(int j=sm-deg[i];j>=0;--j){ // O(n^2)?!
			co[j]=ps2[j+deg[i]]*ivs%mod;
			for(int k=deg[i];k>=0;--k){
				ps2[j+k]=ps2[j+k]-co[j]*pc[i][k]%mod;
				if(ps2[j+k]<0)ps2[j+k]+=mod;
			}
		}
		for(int k=0;k<=deg[i];++k)pe[i][k]=0;
		for(int k=0;k<=deg[i];++k)for(int j=0;j<=sm-deg[i];++j){
			pe[i][k]=(pe[i][k]+k*iv[k+j]%mod*co[j])%mod;
		}
	}
	
	deg[p]=1;
	for(int i:v[p])if(i!=fa[p])deg[p]=max(deg[p],deg[i]+1);
	for(int i=0;i<=deg[p];++i)pc[p][i]=0;
	for(int i:v[p])if(i!=fa[p]){
		for(int j=0;j<=deg[i];++j)
			pc[p][j+1]=(pc[p][j+1]+pc[i][j]*pe[i][j])%mod;
	}
//	cerr<<"Node "<<p<<endl;
//	for(int i=0;i<=sm;++i)cerr<<ps[p][i]<<" ";cerr<<endl;
//	for(int i=0;i<=deg[p];++i)cerr<<pc[p][i]<<" ";cerr<<endl;
}
void work(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i)v[i].clear(),iv[i]=inv(i);
	for(int i=1,a,b;i<n;++i){
		scanf("%d%d",&a,&b);
		v[a].push_back(b);
		v[b].push_back(a);
	}
	precalc(1,0);
	dfs(1);
	ll ans=0;
	for(int i=1;i<=n;++i)for(int s:v[i])if(s!=fa[i])
		for(int j=0;j<=deg[s];++j)ans=(ans+pc[s][j]*(mod+1-pe[s][j])%mod*siz[s])%mod;
	printf("%lld\n",ans);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&tid,&T);
	while(T--)work();
	return 0;
}
