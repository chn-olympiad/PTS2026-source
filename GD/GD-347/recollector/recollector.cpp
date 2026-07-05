#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=5000+5,mod=998244353;
inline int ksm(int a,int b){int cnt=1;while(b){if(b&1)cnt=cnt*a%mod;a=a*a%mod;b>>=1;}return cnt;}
int n,inv[MAXN];vector<int>G[MAXN];
int f[MAXN][MAXN],L[MAXN][MAXN],R[MAXN][MAXN];
int st[MAXN],ed[MAXN],tt[MAXN];
int lin[MAXN],tmp,mx[MAXN],ans,siz[MAXN];
int q1[MAXN],t1,q2[MAXN],t2;
inline void fix(long long&x){x+=(x>>63&mod);}
void dfs(int u,int fa1){
	mx[u]=1;siz[u]=1;
	for(int v:G[u])if(v!=fa1){
		dfs(v,u);mx[u]=max(mx[u],mx[v]+1);
		siz[u]+=siz[v];
	}
	tmp=0;
	sort(G[u].begin(),G[u].end(),[&](int x,int y){
		return mx[x]<mx[y];
	});
	for(int v:G[u])if(v!=fa1)lin[++tmp]=v;
	for(int i=0;i<=mx[u];i++)f[u][i]=0;
	if(tmp==0){f[u][1]=1;return ;}
	L[0][0]=1;
	for(int i=1;i<=tmp;i++){
		st[i]=st[i-1]+mx[lin[i]];
		for(int j=0;j<=st[i];j++)L[i][j]=0;
		t1=0;for(int j=0;j<=st[i-1];j++)if(L[i-1][j])q1[++t1]=j;
		t2=0;for(int j=1;j<=mx[lin[i]];j++)if(f[lin[i]][j])q2[++t2]=j;
		for(int j=1;j<=t1;j++)for(int k=1;k<=t2;k++){
			fix(L[i][q1[j]+q2[k]]+=L[i-1][q1[j]]*f[lin[i]][q2[k]]%mod-mod);
		}
	}
	R[tmp+1][ed[tmp+1]=0]=1;
	for(int i=tmp;i>=1;i--){
		ed[i]=ed[i+1]+mx[lin[i]];
		for(int j=0;j<=ed[i];j++)R[i][j]=0;
		t1=0;for(int j=0;j<=ed[i+1];j++)if(R[i+1][j])q1[++t1]=j;
		t2=0;for(int j=1;j<=mx[lin[i]];j++)if(f[lin[i]][j])q2[++t2]=j;
		for(int j=1;j<=t1;j++)for(int k=1;k<=t2;k++){
			fix(R[i][q1[j]+q2[k]]+=R[i+1][q1[j]]*f[lin[i]][q2[k]]%mod-mod);
		}
	}
	for(int i=1;i<=tmp;i++){
		int res=0;
		for(int j=0;j<=st[i-1]+ed[i+1];j++)tt[j]=0;
		t1=0;for(int j=0;j<=st[i-1];j++)if(L[i-1][j])q1[++t1]=j;
		t2=0;for(int j=0;j<=ed[i+1];j++)if(R[i+1][j])q2[++t2]=j;
		for(int j=1;j<=t1;j++)for(int k=1;k<=t2;k++){
			fix(tt[q1[j]+q2[k]]+=L[i-1][q1[j]]*R[i+1][q2[k]]%mod-mod);
		}
		t1=0;for(int j=0;j<=st[i-1]+ed[i+1];j++)if(tt[j])q1[++t1]=j;
		t2=0;for(int j=0;j<=mx[lin[i]];j++)if(f[lin[i]][j])q2[++t2]=j;
		for(int j=1;j<=t1;j++)for(int k=1;k<=t2;k++){
			int now=tt[q1[j]]*f[lin[i]][q2[k]]%mod*q2[k]%mod*inv[q1[j]+q2[k]]%mod;
			fix(f[u][q2[k]+1]+=now-mod),fix(res+=now-mod);
		}
		fix(ans+=res*(siz[u]-siz[lin[i]]-1)%mod-mod);
	}
}
inline void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)G[i].clear();
	inv[0]=inv[1]=1;for(int i=2;i<=n;i++)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	ans=0;dfs(1,0);
	cout<<ans<<"\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	int C,T;cin>>C>>T;while(T--)solve();
}
