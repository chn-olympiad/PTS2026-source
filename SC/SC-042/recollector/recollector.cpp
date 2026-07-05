#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=5e3;
const int mod=998244353;
int ksm(int x,int y){
	int res=1;
	while(y){
		if(y&1)res=res*x%mod;
		y>>=1;x=x*x%mod;
	}
	return res;
}
int n,x,y,dp[maxn+5][maxn+5],F[maxn+5],dept[maxn+5],mxdep[maxn+5],tmp[maxn+5],leaf[maxn+5],fa[maxn+5],size[maxn+5],G[maxn+5][maxn+5];
int Inv[maxn+5];
vector <int> rood[maxn+5];
//dp[to][len]:表示重链连向哪个儿子和相应长度
void dfs(int now,int fat){
	fa[now]=fat;size[now]=1;
	dept[now]=dept[fat]+1;mxdep[now]=1;
	leaf[now]=1;
	for(int to:rood[now]){
		if(to==fat)continue;
		leaf[now]=0;
		dfs(to,now);size[now]+=size[to];
		mxdep[now]=max(mxdep[to]+1,mxdep[now]);
	}
	for(int to:rood[now])if(to!=fat){
		if(!leaf[to]){
			for(int v:rood[to])if(v!=now)for(int j=0;j<=mxdep[v]+1;j++){
				(G[to][j]+=dp[v][j])%=mod;
			}
		}else{
			G[to][1]=1;
		}
	}
	if(!leaf[now]){
		memset(F,0,sizeof F);F[0]=1;int up=0;
		for(int to:rood[now])if(to!=fat){
			for(int i=0;i<=up;i++)tmp[i]=F[i],F[i]=0;
			for(int i=0;i<=up;i++){
				for(int j=1;j<=mxdep[to];j++){
					(F[i+j]+=tmp[i]*G[to][j])%=mod;
				}
			}
			up+=mxdep[to];
		}
		for(int i=0;i<=up;i++)tmp[i]=F[i];
		for(int aim:rood[now])if(aim!=fat){
			int add=0;
			for(int j=mxdep[aim];j>=1;j--)if(G[aim][j])add=j;
			int inv=ksm(G[aim][add],mod-2);
			for(int i=add;i<=up;i++)F[i]=tmp[i];
			for(int i=add;i<=up;i++)if(F[i]){
				F[i]=F[i]*inv%mod;
				for(int j=1;j<=mxdep[aim]-add&&i+j<=up;j++){
					(F[i+j]+=mod-G[aim][j+add]*F[i]%mod)%=mod;
				}
			}
			for(int i=add;i<=mxdep[aim];i++)if(G[aim][i]){
				for(int j=0;j<=up-mxdep[aim];j++)if(F[j+add]){
					(dp[aim][i+1]+=i*G[aim][i]%mod*F[j+add]%mod*Inv[i+j])%=mod;
				}
			}
		}
//		cout<<"\n\n";
	}
}
void solve(){
	for(int i=1;i<=n;i++){
		rood[i].clear();
		for(int j=0;j<=mxdep[i]+1;j++)dp[i][j]=G[i][j]=0;
	}
	cin>>n;
	if(n==1){
		cout<<"0\n";
		return;
	}
	for(int i=1;i<n;i++){
		cin>>x>>y;
		rood[x].emplace_back(y);
		rood[y].emplace_back(x);
	}
	dfs(1,0);
	int ans=0;
	for(int son=1;son<=n;son++){
		int now=fa[son];
		for(int len=1;len<=n;len++)if(dp[son][len]){//给其他子树+dp[son][len]
			(ans+=dp[son][len]*(size[now]-1-size[son]))%=mod;
		}
	}
	cout<<ans<<"\n";
	//特判n=1;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	Inv[0]=1;for(int i=1;i<=maxn;i++)Inv[i]=ksm(i,mod-2);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int test_id,test;
	cin>>test_id>>test;
	while(test--)solve();
	return 0;
}
//考虑背包内部合并
//考虑合并时用到的有重链长度和,这个长度的概率,
//考虑令F[sumlen]为合并完儿子后重链和为len的概率,sumlen<=size
//枚举从哪个儿子继承上来,以及重链底部,剩下的儿子还是背包
//O(n^3),不难有分治背包做到n^2 log n,感觉能撤销背包?
//考虑单次撤销 x 复杂度为 V-x
//撤销一个集合 S 复杂度为 |S|V (S中选且仅选 1 个)
//感觉能分析到 n^2?
//先写n^3证明正确性
//然后你的意思是我 n^3 大样例跑了 1.1s?
//换成撤销背包复杂度好像假了,但是极限情况只有1.2s
//