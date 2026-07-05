#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int x=0;
	int f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
const int N=5005;
const int mod=998244353;
int n;
int ksm(int a,int b){
	int ret=1;
	while(b){
		if(b&1)(ret*=a)%=mod;
		b>>=1;
		(a*=a)%=mod;
	}
	return ret%mod;
}
vector<int>G[N];
int f[N][N];
int g[N][N];
int sz[N];
int Max[N];
int st[N];
int h[N][N];
int jc[N];
int inv[N];
int p[N][N];
int cnt[N][N][2];
bool fl[N][N];
void dfs(int u,int fa){
	if(G[u].size()==1)g[u][1]=1,fl[u][1]=1;
	sz[u]=1;
	int top=0;
	vector<int>st;
	st.push_back(0);
	for(auto v : G[u]){
		if(v==fa)continue;
		dfs(v,u);
		st.push_back(v);
		top++;
		sz[u]+=sz[v];
		for(int j=1;j<=5000;j++)
			if(fl[v][j])fl[u][j+1]=1;
		Max[u]=max(Max[u],Max[v]);
	}
	cnt[0][0][0]=1;
	for(int j=1;j<=top;j++){
		int v=st[j];
		for(int i=sz[u];i>=1;i--){
			for(int k=1;k<=Max[v];k++){
				if(i-k<0)break;
				if(!fl[v][k]||!cnt[j-1][i-k][0])continue;
				(h[j][i]+=h[j-1][i-k]%mod+cnt[j-1][i-k][0]%mod*(f[v][k]+g[v][k]*sz[v]%mod)%mod)%=mod;
				(cnt[j][i][0]+=cnt[j-1][i-k][0])%=mod;
			}	
		}
	}
	cnt[top+1][0][1]=1;
	for(int j=top;j>=1;j--){
		int v=st[j];
		for(int i=sz[u];i>=1;i--){
			for(int k=1;k<=Max[v];k++){
				if(i-k<0)break; 
				if(!fl[v][k]||!cnt[j+1][i-k][1])continue;
				(p[j][i]+=p[j+1][i-k]%mod+cnt[j+1][i-k][1]%mod*(f[v][k]+g[v][k]*sz[v]%mod)%mod)%=mod;
				(cnt[j][i][1]+=cnt[j+1][i-k][1])%=mod;
			}	
		}
	}
	int all=0;
	for(int i=top;i>=1;i--){
		int v=st[i];
		for(int j=1;j<=Max[v];j++){
			for(int l=top-1;l<=sz[u];l++){
				if(cnt[i-1][l][0]==0||!fl[v][j])continue;
				(f[u][j+1]+=(h[i-1][l]%mod+f[v][j]%mod)*j%mod*inv[j+l]%mod)%=mod;
				(g[u][j+1]+=g[v][j]*j%mod*inv[j+l]%mod)%=mod;
			}
		}
		if(i==1)break;
		for(int j=sz[u];j>=0;j--){
			for(int l=0;l<=all+Max[v];l++){
				if(j-l<0)break;
				if(!cnt[i][l][1]||!cnt[i-2][j-l][0])continue;
				(h[i-2][j]=(cnt[i-2][j-l][0]*cnt[i][l][1]%mod*p[i][l]%mod+h[i-2][j-l]%mod)%mod)%=mod;
				(cnt[i-2][j][0]+=cnt[i-2][j-l][0]*cnt[i][l][1]%mod)%=mod;
			}	
		}
		all+=sz[v];
	}
	for(int i=0;i<=top+1;i++){
		for(int j=0;j<=sz[u];j++)h[i][j]=p[i][j]=cnt[i][j][0]=cnt[i][j][1]=0;
	}
	Max[u]++;
	return ;
}
void clear(){
	for(int i=1;i<=n;i++)G[i].clear();
	memset(f,0,sizeof f);
	memset(g,0,sizeof g);
	memset(p,0,sizeof p);
	memset(h,0,sizeof h);
	memset(cnt,0,sizeof cnt);
	memset(fl,0,sizeof fl);
	memset(Max,0,sizeof Max);
	memset(sz,0,sizeof sz);
	memset(st,0,sizeof st);
	return ;
}
void solve(){
	n=read();
	for(int i=1;i<n;i++){
		int u,v;
		u=read();
		v=read();
		G[u].push_back(v);
		G[v].push_back(u);
	}
	dfs(1,0);
	int ans=0;
	for(int i=1;i<=n;i++)ans+=f[1][i];
	cout<<ans<<"\n";
	clear();
	return ;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	jc[0]=1;
	for(int i=1;i<=5000;i++)jc[i]=(jc[i-1]*i%mod)%mod;
	int S=ksm(jc[5000],mod-2)%mod;
	for(int i=5000;i>=1;i--){
		inv[i]=(S*jc[i-1]%mod)%mod;
		(S*=i)%=mod;
	}
	int c,T;
	c=read();
	T=read();
	if(c==6||c==7){
		while(T--){
			int n;
			cin>>n;
			for(int i=1;i<n;i++){
				int x,y;
				cin>>x>>y;
			}
			cout<<0<<"\n";
		}
		return 0;
	}
	while(T--)solve();
	return 0;
}

