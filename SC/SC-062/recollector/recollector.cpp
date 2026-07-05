#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define INF 0x3f3f3f3f
#define llINF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int P=998244353,N=5e3+10;
int add(int x,int y){ return x+y>=P?x+y-P:x+y; }
int sub(int x,int y){ return x-y<0?x-y+P:x-y; }
int qpow(int a,int k){
	int res=1;
	while(k){
		if(k&1) res=1ll*res*a%P;
		a=1ll*a*a%P,k>>=1;
	}
	return res;
}
int Inv(int x){ return qpow(x,P-2); }
int n;
vector<int> T[N];
namespace Solven2{
	int dp[N][N],bot[N],prob[N];
	int tmp[N],suf[N],dif[N];
	int ans[N],iv[N];
	void dfs(int u,int fath){
		int flag=0;
		for(auto v:T[u]) if(v!=fath){
			flag=1;
			dfs(v,u);
			bot[u]=max(bot[u],bot[v]+1);
		}
		//叶子节点特判一下，防止神秘 
		if(!flag){
			dp[u][1]=1;
			return;
		}
		int siz=0;
		for(int i=1;i<=n;i++) suf[i]=prob[i]=0;
		prob[0]=1;
		//求总链长为 i 的概率 prob 
		for(auto v:T[u]) if(v!=fath){
			for(int i=0;i<=siz;i++) tmp[i]=prob[i];
			for(int i=0;i<=siz+bot[v];i++) prob[i]=0;
			for(int i=0;i<=siz;i++){
				for(int j=1;j<=bot[v];j++){
					prob[i+j]=add(prob[i+j],1ll*tmp[i]*dp[v][j]%P);
				}
			}
			siz+=bot[v];
		}
		//求选中 v 的概率，并将这个值加给其它子树
		//相当于加轻边期望
		//顺便求 dp_u 
		int totpl=0;
		for(auto v:T[u]) if(v!=fath){
			int res=0;
			for(int i=0;i<=siz;i++) suf[i]=0;
			int sz=0;
			suf[0]=1;
			for(auto p:T[u]) if(p!=v&&p!=fath){
				for(int i=0;i<=sz;i++) tmp[i]=suf[i];
				for(int i=0;i<=sz+bot[p];i++) suf[i]=0;
				for(int i=0;i<=sz;i++){
					for(int j=1;j<=bot[p];j++){
						suf[i+j]=add(suf[i+j],1ll*tmp[i]*dp[p][j]%P);
					}
				}
				sz+=bot[p];
			}
			for(int i=1;i<=bot[v];i++){
				for(int j=i;j<=siz;j++){
					res=add(res,1ll*i*iv[j]%P*dp[v][i]%P*suf[j-i]%P);
					dp[u][i+1]=add(dp[u][i+1],1ll*i*iv[j]%P*dp[v][i]%P*suf[j-i]%P);
				}
			}
			dif[v]=sub(0,res),totpl=add(totpl,res);
		}
		for(auto v:T[u]) if(v!=fath){
			dif[v]=add(dif[v],totpl);
			ans[v]=dif[v];
		}
	}
	void calc(int u,int fath){
		for(auto v:T[u]) if(v!=fath){
			ans[v]=add(ans[v],ans[u]);
			calc(v,u);
		}
	}
	void solve(){
		cin>>n;
		for(int i=1;i<=n;i++){
			iv[i]=qpow(i,P-2);
			bot[i]=1;
			dif[i]=ans[i]=0;
			T[i].clear();
			for(int j=0;j<=n;j++) dp[i][j]=0;
		}
		for(int i=1;i<n;i++){
			int u,v; cin>>u>>v;
			T[u].push_back(v);
			T[v].push_back(u);
		}
		dfs(1,0);
		calc(1,0);
		int res=0;
		for(int i=1;i<=n;i++) res=add(res,ans[i]);
		cout<<res<<"\n";
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int c,T; cin>>c>>T;
	while(T--){
		Solven2::solve();
	}
	
	return 0;
}