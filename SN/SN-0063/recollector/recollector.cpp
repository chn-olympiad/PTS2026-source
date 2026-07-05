//SN-0063 蔡青辰 西安高新区第三初级中学 
//大家好我叫FFT，希望能在洛谷省选那个搞笑的展示人们代码的帖子（叫什么来着???）火一把。 
#include<iostream>
#include<vector>
using namespace std;
int c,t,n,u,v,fa[5000];
long long f[5000][5001],gp0[5001],gp[5001],gn[5001][5001],g[5001],q[5000],sum,res;
vector<int> tr[5000];
const long long mod=998244353;
long long inv(long long x){
	res=1;
	for(long long i=mod-2;i;i>>=1){
		if(i&1)res=(res*x)%mod;
		x=(x*x)%mod;
	}return res;
}void dfs(int x){
	q[x]=0;
	for(int i=1;i<=n;i++)f[x][i]=0;
	if(tr[x].size()<=1)f[x][1]=1;
	for(int i:tr[x])if(i^fa[x])fa[i]=x,dfs(i);
	gn[tr[x].size()][0]=1;
	for(int j=1;j<=n;j++)gn[tr[x].size()][j]=0;
	for(int i=tr[x].size()-1;i>=0;i--){
		if(tr[x][i]==fa[x]){
			for(int j=0;j<=n;j++)gn[i][j]=gn[i+1][j];
			continue;
		}for(int j=0;j<=n;j++)gn[i][j]=0;
		for(int j=0;j<=n;j++){
			for(int k=0;k<=n-j;k++){
				gn[i][j+k]=(gn[i][j+k]+(gn[i+1][j]*f[tr[x][i]][k])%mod)%mod;
			}
		}
	}gp[0]=1;
	for(int j=1;j<=n;j++)gp[j]=0;
	for(int i=0;i<tr[x].size();i++){
		if(tr[x][i]==fa[x])continue;
		for(int j=0;j<=n;j++){
			g[j]=0;
			for(int k=0;k<=j;k++){
				g[j]=(g[j]+(gp[k]*gn[i+1][j-k])%mod)%mod;
			}
		}for(int j=0;j<n;j++){
			for(int k=0;k<=n-j;k++){
				f[x][j+1]=(f[x][j+1]+(((f[tr[x][i]][j]*g[k])%mod*j)%mod*inv(j+k))%mod)%mod;
			}
		}
		for(int j=0;j<=n;j++)gp0[j]=0;
		for(int j=0;j<=n;j++){
			for(int k=0;k<=n-j;k++){
				gp0[j+k]=(gp0[j+k]+(gp[j]*f[tr[x][i]][k])%mod)%mod;
			}
		}for(int j=0;j<=n;j++)gp[j]=gp0[j];
	}return;
}void bfs(int x){
	sum=(sum+q[x])%mod;
	gn[tr[x].size()][0]=1;
	for(int j=1;j<=n;j++)gn[tr[x].size()][j]=0;
	for(int i=tr[x].size()-1;i>=0;i--){
		if(tr[x][i]==fa[x]){
			for(int j=0;j<=n;j++)gn[i][j]=gn[i+1][j];
			continue;
		}for(int j=0;j<=n;j++)gn[i][j]=0;
		for(int j=0;j<=n;j++){
			for(int k=0;k<=n-j;k++){
				gn[i][j+k]=(gn[i][j+k]+(gn[i+1][j]*f[tr[x][i]][k])%mod)%mod;
			}
		}
	}gp[0]=1;
	for(int j=1;j<=n;j++)gp[j]=0;
	for(int i=0;i<tr[x].size();i++){
		if(tr[x][i]==fa[x])continue;
		for(int j=0;j<=n;j++){
			g[j]=0;
			for(int k=0;k<=j;k++){
				g[j]=(g[j]+(gp[k]*gn[i+1][j-k])%mod)%mod;
			}
		}for(int j=0;j<=n;j++){
			for(int k=0;k<=n;k++){
				q[tr[x][i]]=(q[tr[x][i]]+(((g[j]*f[tr[x][i]][k])%mod*k)*inv(j+k))%mod)%mod;
			}
		}q[tr[x][i]]=(q[x]+1-q[tr[x][i]]+mod)%mod;
		for(int j=0;j<=n;j++)gp0[j]=0;
		for(int j=0;j<=n;j++){
			for(int k=0;k<=n-j;k++){
				gp0[j+k]=(gp0[j+k]+(gp[j]*f[tr[x][i]][k])%mod)%mod;
			}
		}for(int j=0;j<=n;j++)gp[j]=gp0[j];
	}for(auto i:tr[x])if(i!=fa[x])bfs(i);
	return;
}int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d",&n),sum=0;
		for(int i=0;i<n;i++)tr[i].clear();
		for(int i=0;i<n-1;i++){
			scanf("%d%d",&u,&v),u--,v--;
			tr[u].push_back(v),tr[v].push_back(u);
		}q[0]=0,dfs(0),bfs(0),printf("%lld\n",sum);
	}return 0;
}//FFT_NTT_Chtholly_ODT_CSP_J_S_NOIP_SNOI_++RP
