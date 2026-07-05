#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,mod=998244353;
int ksm(int a,int b){
	int ret=1;
	while(b){
		if(b&1)ret=ret*a%mod;
		b>>=1;
		a=a*a%mod;
	}
	return ret;
}
int n,tot,head[N],f[N][N],g[N][N],h[N],dp[N],ny[N],dep[N];
struct node{
	int next,to;
}edge[N<<1];
void read(int from,int to){
	edge[++tot]={head[from],to};
	head[from]=tot;
}
int d[N][N],q[N],ss[N];
void dfs(int x,int fa){
	dep[x]=1;
	int num=0;
	for(int i=head[x];i;i=edge[i].next){
		int y=edge[i].to;
		if(y==fa)continue;
		dfs(y,x);
		dep[x]=max(dep[y]+1,dep[x]);
	}
	for(int i=head[x];i;i=edge[i].next){
		int y=edge[i].to;
		if(y==fa)continue;
		q[++num]=y;
	}
	int siz=0;
	d[0][0]=1;
	for(int i=1;i<=num;i++){
		int y=q[i];
		for(int j=0;j<=siz;j++){
			for(int k=0;k<=dep[y];k++){
				d[i][j+k]=(d[i-1][j]*f[y][k]+d[i][j+k])%mod;
			}
		}
		siz+=dep[y];
	}
	g[x][0]=1;
	int oo=siz;
	siz=0;
	for(int i=num;i>=1;i--){
		int y=q[i];
		for(int k=0;k<=siz;k++){
			for(int j=0;j<=oo-siz-dep[y];j++){
				ss[j+k]=(ss[j+k]+g[x][k]*d[i-1][j])%mod;
			}
		}
		for(int k=0;k<=dep[y];k++){
			int ret=0;
			for(int j=0;j<=oo-dep[y];j++){
				ret=(ret+f[y][k]*ss[j]%mod*k%mod*ny[j+k])%mod;
				
			}
			dp[y]=(dp[y]+ret)%mod;
			f[x][k+1]=(f[x][k+1]+ret)%mod;
		}
		for(int j=0;j<=siz;j++){
			for(int k=0;k<=dep[y];k++){
				h[j+k]=(h[j+k]+g[x][j]*f[y][k])%mod;
			}
		}
		for(int j=0;j<=n;j++)ss[j]=0;
		siz+=dep[y]; 
		for(int j=0;j<=siz;j++)g[x][j]=h[j],h[j]=0;
	}
	int fl=0;
	for(int i=1;i<=num;i++){
		int y=q[i];
		if(y==fa)continue;
		for(int j=0;j<=n;j++)d[i][j]=0;
		fl=1;
	}
	if(!fl)f[x][1]=1;
}
int ans,L[N];
void dfs2(int x,int fa){
	ans=(ans+L[x])%mod;
	for(int i=head[x];i;i=edge[i].next){
		int y=edge[i].to;
		if(y==fa)continue;
		L[y]=(L[x]+1-dp[y]+mod)%mod;
		dfs2(y,x);
	}
}
void solve(){
	cin>>n;
	ans=tot=0;
	for(int i=1;i<=n;i++)head[i]=dp[i]=L[i]=0;
	for(int i=1;i<=n;i++)for(int j=0;j<=n;j++)f[i][j]=g[i][j]=0;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		read(x,y),read(y,x);
	}
	dfs(1,0);
	dfs2(1,0);
//	for(int i=1;i<=n;i++){
//		for(int j=0;j<=n;j++){
//			cout<<f[i][j]<<" ";
//		}
//		cout<<"\n";
//	}
//	for(int i=1;i<=n;i++){
//		cout<<i<<" "<<dp[i]<<endl<<endl;
//	}
	cout<<ans<<"\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c,t;
	ny[0]=1;
	for(int i=1;i<=N-10;i++)ny[i]=ksm(i,mod-2);
	cin>>c>>t;
	while(t--)solve();
//	cout<<ny[45]*8%mod<<endl;
	return 0;
}
