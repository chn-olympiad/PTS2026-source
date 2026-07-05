//SN-0068张芃浩 西安交通大学附属中学 
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int md=998244353;
int qpw(int x,int y){
	int ans=1;
	while(y){
		if(y&1)
			ans=ans*x%md;
		x=x*x%md;
		y/=2;
	}
	return ans;
}
int inv[20001];
void init(){
	for(int i=1;i<=20000;i++)
		inv[i]=qpw(i,md-2);
}
int dp[5001][5001];//从i开始的重链长为j的概率 
vector<int>to[5001];
int n,len[5001],fa[5001],son[5001],siz[5001];//len为最长链长度 
void dfs(int x,int f){
	fa[x]=f,son[x]=to[x].size(),siz[x]=1;
	for(int i:to[x]){
		if(i==f)
			continue;
		dfs(i,x);
		len[x]=max(len[x],len[i]);
		siz[x]+=siz[i];
	}
	len[x]++;
}
int pre[5001][5001],suf[5001][5001];//pre[i][j]:前i个儿子的重链长度和为j的概率 suf[i][j]:i及后面的儿子重链长度和为j的概率 x:pre[x]&suf[x+1]
int psb[5001];//除去某个儿子外，其他的东西和为j的概率 
int ans=0;
void dfs1(int x){
	if(x!=1&&son[x]==1){//叶子 
		dp[x][1]=1;
		return;
	}
	for(int i=0;i<son[x];i++)
		if(to[x][i]!=fa[x])
			dfs1(to[x][i]);
	int cur=0;
	pre[0][0]=1,suf[son[x]][0]=1;
	for(int i=0;i<son[x];i++){
		if(to[x][i]==fa[x]){
			for(int j=0;j<=cur;j++)
				pre[i+1][j]=pre[i][j];
		}
		else{
			for(int j=0;j<=cur;j++){//之前的长度 
				for(int k=1;k<=len[to[x][i]];k++){//儿子的长度 
					pre[i+1][j+k]+=pre[i][j]*dp[to[x][i]][k];
					pre[i+1][j+k]%=md;
				}
			}
			cur+=len[to[x][i]];
		}
	}
	cur=0;
	for(int i=son[x]-1;i>=0;i--){
		if(to[x][i]==fa[x]){
			for(int j=0;j<=cur;j++)
				suf[i][j]=suf[i+1][j];
		}
		else{
			for(int j=0;j<=cur;j++){
				for(int k=1;k<=len[to[x][i]];k++){
					suf[i][j+k]+=suf[i+1][j]*dp[to[x][i]][k];
					suf[i][j+k]%=md;
				}
			}
			cur+=len[to[x][i]];
		}
	}
	int prep=0,sufp=cur;
	for(int i=0;i<son[x];i++){
		if(to[x][i]==fa[x])
			continue;
		sufp-=len[to[x][i]];
		for(int j=0;j<=prep;j++){//处理出所有其他儿子和为某个东西的概率 
			for(int k=0;k<=sufp;k++){
				psb[j+k]+=pre[i][j]*suf[i+1][k];
				psb[j+k]%=md;
			}
		}
		int pbb=0;//这个点当选重儿子的概率 
		for(int j=0;j<=prep+sufp;j++){
			for(int k=1;k<=len[to[x][i]];k++){
				pbb += psb[j] * dp[to[x][i]][k] % md * k % md * inv[j+k];//这种情况出现的概率乘以在这种情况下这个点为重儿子的概率 
				pbb %= md;
			}
		}
		ans+=(1-pbb+md)*siz[to[x][i]];//不当选重儿子的话，其子树内所有点都要多跳一条轻边 
		ans%=md;
		for(int k=1;k<=len[to[x][i]];k++)
			dp[x][k+1] += pbb * dp[to[x][i]][k], dp[x][k+1] %= md;//更新dp[x] 
		for(int j=0;j<=prep+sufp;j++)
			psb[j]=0;//清空 
		prep += len[to[x][i]];
	}
	cur=0;
	for(int i=0;i<=son[x];i++){
		for(int j=0;j<=cur;j++)
			pre[i][j]=0;
		if(i!=son[x]&&to[x][i]!=fa[x])
			cur+=len[to[x][i]];
	}
	cur=0,suf[son[x]][0]=0,pre[0][0]=0;
	for(int i=son[x]-1;i>=0;i--){
		if(to[x][i]!=fa[x])
			cur+=len[to[x][i]];
		for(int j=0;j<=cur;j++)
			suf[i][j]=0;
	}
}
void work(){
	ans=0;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		to[u].push_back(v),to[v].push_back(u);
	}
	dfs(1,0);
	dfs1(1);
	cout<<ans<<'\n';
	memset(dp,0,sizeof(dp));
	for(int i=1;i<=n;i++)
		to[i].clear();
	memset(len,0,sizeof(len));
	memset(fa,0,sizeof(fa));
	memset(siz,0,sizeof(siz));
	memset(son,0,sizeof(son));
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	init();
	int c,t;
	cin>>c>>t;
	while(t--)
		work();
	return 0;
}
