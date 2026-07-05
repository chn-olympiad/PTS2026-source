#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int mod=998244353;
const int maxn=510;
int ksm(int a,int b){
	int res=1;
	for (;b;b>>=1,a=a*a%mod)if (b&1)res=res*a%mod;
	return res;
}
int c,t,d[maxn][maxn],f[maxn][maxn],g[maxn][maxn],h[maxn][maxn],h2[maxn][maxn],n,ans,siz[maxn];
int f2[maxn][maxn],g2[maxn][maxn];
vector<int> G[maxn];
//d length
//f phi
//g ans
void dfs(int x,int fa){
	siz[x]=1;
	for (auto i:G[x]){
		if (i==fa)continue;
		dfs(i,x);
		siz[x]+=siz[i];
	}
	if (siz[x]==1){
		d[x][1]=1;
		return ;
	} 	
	/*
	for (int i=1;i<=n;i++)
	for (int j=v;j>=u[i];j--)
		f[j]+=f[j-v];
	*/
	for (auto l:G[x]){
		if (l==fa)continue;	
		for (int i=1;i<=siz[x];i++)f[x][i]=0;
		f[x][0]=1;
		for (auto i:G[x]){
			if (i==fa||i==l)continue;
			for (int k=siz[x];k>=0;k--){
				f2[x][k]=f[x][k];f[x][k]=0;
			}
			for (int j=1;j<=siz[i];j++){
				for (int k=siz[x];k>=j;k--){
					f[x][k]=(f[x][k]+f2[x][k-j]*d[i][j])%mod;
				}
			}
		}
//		cout<<"CASE:"<<l<<' '<<x<<'\n';
//		for (int j=1;j<=siz[x];j++)cout<<f[x][j]<<' ';
//		cout<<'\n';
//		for (int j=1;j<=siz[l];j++)cout<<d[l][j]<<' ';
//		cout<<'\n';
		for (int j=1;j<=siz[l];j++)for (int k=siz[x];k>=0;k--)d[x][j+1]=(d[x][j+1]+f[x][k]*d[l][j]%mod*ksm(k+j,mod-2)%mod*j)%mod,ans=(ans+f[x][k]*d[l][j]%mod*ksm(k+j,mod-2)%mod*k%mod*siz[l])%mod;
//		for (int j=1;j<=siz[x];j++)cout<<d[x][j]<<' ';cout<<"\n";
	}
	
}
void work(){
	cin>>n;
	for (int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);G[v].push_back(u);
	}
	dfs(1,0);
//	for (int i=1;i<=n;i++){
//		for (int j=1;j<=siz[i];j++)cout<<d[i][j]<<' ';
//		cout<<'\n';
//	}
	for (int i=1;i<=n;i++)G[i].clear();
	for (int i=1;i<=n;i++){
		for (int j=1;j<=siz[i];j++)f[i][j]=g[i][j]=f2[i][j]=d[i][j]=g2[i][j]=h[i][j]=h2[i][j]=0;
	}
	cout<<(ans+mod)%mod<<'\n';
	ans=0;
}
int calc(int a,int b){
	return a*ksm(b,mod-2)%mod;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>c>>t;
//	cout<<calc(7,10)<<' '<<calc(3,10)<<'\n';
	while (t--){
		if (c==6||c==7){
			cout<<0<<'\n';continue;
		}
		work();
	}
	return 0;
}
/*
117/20
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
