//可以对于每条边都求出它有多少概率是重边
//f_{i,j} 表示第 i 个点往下重链长度为 j 的概率
//对于一个父亲节点，先用儿子做背包，求出 g_{i}——重链长度和为 i 的概率
//10:11 48pts，先跳了
#include<bits/stdc++.h>
using namespace std;
//bool st;
const int N=5010,MO=998244353;
int c,T,n,x,y,sz[N],len[N],lst[N],nxt[N];
int Ans,inv[N],p[N],ans[N],g[N],f[N][N],pre[N][N],suf[N][N];
vector<int> G[N];
int fp(int x,int y){
	int t=1;
	while(y){
		if(y&1) t=1LL*t*x%MO;
		x=1LL*x*x%MO,y>>=1;
	}
	return t;
}
void add(int &x,int y){
	x+=y;
	if(x>=MO) x-=MO;
}
void dfs(int x,int lx){
	for(auto y:G[x]){
		if(y==lx) continue;
		dfs(y,x);
	}
	len[x]=1;
	int lsty=0;
	sz[x]=0,pre[0][0]=1;
	for(int k=0;k<(int)G[x].size();k++){
		int y=G[x][k];
		if(y==lx) continue;
		for(int i=0;i<=sz[x]+len[y];i++) pre[y][i]=0;
		lst[y]=lsty;
		for(int i=0;i<=sz[x];i++){
			for(int j=1;j<=len[y];j++){
				add(pre[y][i+j],1LL*pre[lst[y]][i]*f[y][j]%MO);
			}
		}
		lsty=y;
		sz[x]+=len[y];
		len[x]=max(len[x],len[y]+1);
	}
	int nxty=0;
	sz[x]=0,suf[0][0]=1;
	for(int k=(int)G[x].size()-1;~k;k--){
		int y=G[x][k];
		if(y==lx) continue;
		for(int i=0;i<=sz[x]+len[y];i++) suf[y][i]=0;
		nxt[y]=nxty;
		for(int i=0;i<=sz[x];i++){
			for(int j=1;j<=len[y];j++){
				add(suf[y][i+j],1LL*suf[nxt[y]][i]*f[y][j]%MO);
			}
		}
		nxty=y;
		sz[x]+=len[y];
	}
	for(auto y:G[x]){
		if(y==lx) continue;
		for(int i=0;i<=sz[x];i++) g[i]=0;
		for(int i=0;i<=sz[x];i++){
			for(int j=0;i+j<=sz[x];j++){
				add(g[i+j],1LL*pre[lst[y]][i]*suf[nxt[y]][j]%MO); 
			}
		}
		for(int i=1;i<=len[y];i++){//长度
			for(int j=0;i+j<=sz[x];j++){//其余长度
				int v=1LL*f[y][i]*g[j]%MO*i%MO*inv[i+j]%MO;
				add(f[x][i+1],v);
				add(p[y],v);
			}
		}
	}
	if(G[x].size()==1) f[x][1]=1;
}
void DFS(int x,int lx){
	for(auto y:G[x]){
		if(y==lx) continue;
		ans[y]=(ans[x]+1-p[y]+MO)%MO;
		DFS(y,x);
	}
}
void solve(){
	scanf("%d",&n);
	for(int i=0;i<=n;i++){
		G[i].clear();
		for(int j=0;j<=n;j++) f[i][j]=pre[i][j]=suf[i][j]=0;
		sz[i]=p[i]=ans[i]=lst[i]=nxt[i]=len[i]=g[i]=0;
	}
	for(int i=1;i<n;i++){
		scanf("%d%d",&x,&y);
		G[x].push_back(y),G[y].push_back(x);
	}
	dfs(1,0);
	DFS(1,0);
	Ans=0;
	for(int i=1;i<=n;i++){
		add(Ans,ans[i]);
	}
	printf("%d\n",Ans);
}
//bool ed;
int main(){
//	system("fc recollector.out recollector6.ans");
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	cout<<((&st)-(&ed))/1024/1024<<endl;
	scanf("%d%d",&c,&T);
	for(int i=1;i<N;i++) inv[i]=fp(i,MO-2);
	while(T--) solve();
	return 0;
}
