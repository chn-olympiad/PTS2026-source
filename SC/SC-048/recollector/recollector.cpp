#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005,mod=998244353;
int n,siz[N],rec_siz[N],len[N],c,t;
vector<int> g[N][N],f[N][N];
int JC[N],inv[N],INV[N];
int qpow(int x,int p){
	int y=1;
	while(p){
		if(p&1) y=y*x%mod;
		x=x*x%mod,p>>=1;
	}
	return y;
}
vector<int> lin[N];
void pre_DFS(int now,int fa){
	rec_siz[now]=1;
	for(int to:lin[now]) if(to!=fa) pre_DFS(to,now),rec_siz[now]+=rec_siz[to];
} 
void DFS(int now,int fa){
	siz[now]=0;
	for(int i=0;i<=rec_siz[now];i++){
		f[now][i].resize(rec_siz[now]+2);
		g[now][i].resize(rec_siz[now]+2);
		for(int j=0;j<rec_siz[now]+2;j++) f[now][i][j]=g[now][i][j]=0;
	}
	f[now][0][0]=0,g[now][0][0]=1;
	
	for(int to:lin[now]) if(to!=fa){
		DFS(to,now);
		vector<int> sum_to(siz[to]+1,0),sum_val(siz[to]+1,0);
		for(int i=1;i<=siz[to];i++) for(int j=0;j<=siz[to];j++){
			(sum_to[i]+=g[to][j][i-1])%=mod;
			(sum_val[i]+=f[to][j][i-1])%=mod;
		}
//		printf("+%d %d %d\n",to,sum_to[1],sum_val[1]);
		for(int i=0;i<=siz[to];i++){
			vector<int>().swap(g[to][i]);
			vector<int>().swap(f[to][i]);
		}
		
//		printf("+%d %d\n",to,sum_to[1]);
		for(int x=siz[now];x>=0;x--){
			for(int k=1;k<=siz[to];k++){
				int po=(x!=0?x:1)*inv[x+k]%mod,poto=po*sum_to[k]%mod;
//				int va=g[now][x][y]
//				printf("+%d %d %d %d %d %d ++%d %d %d %d %d\n",now,to,x,k,po,poto,sum_to[k],g[now][x][0],f[now][x][0],g[now][x][1],f[now][x][1]);
				for(int y=0;y<=x;y++){
					(g[now][x+k][y]+=g[now][x][y]*poto)%=mod;
					(f[now][x+k][y]+=f[now][x][y]*poto%mod+sum_val[k]*g[now][x][y]%mod*po%mod+siz[to]*poto%mod*g[now][x][y])%=mod;
				}
				(g[now][x+k][k]+=g[now][x][0]*k%mod*poto)%=mod; 
				(f[now][x+k][k]+=k*(f[now][x][0]*poto%mod+sum_val[k]*g[now][x][0]%mod*po%mod)%mod)%=mod;
				
			}
			for(int y=0;y<=x;y++) g[now][x][y]=f[now][x][y]=0;
//			if(siz[now]!=0){
//				for(int i=0;i<=siz[now];i++){
//					g[now][i][0]=f[now][i][0]=0;
//				}
//			}
		}
		siz[now]+=siz[to];
		
	}
	
	
	siz[now]++;
	if(siz[now]!=1){
		for(int i=0;i<=siz[now];i++){
			g[now][i][0]=f[now][i][0]=0;
		}
	}
//	if(now==2) printf("!%d %d\n",g[2][2][0],siz[now]);
//	printf("#%d %d %d\n",now,rec_siz[now],siz[now]);
}
void solve(){
	cin>>n;
	if(n==1){
		cout<<"0\n";
		return;
	}
	for(int i=0;i<=n;i++){
		lin[i].clear();
		siz[i]=len[i]=0;
	}
	
	bool flag=1;
	for(int i=1,u,v;i<n;i++) cin>>u>>v,flag=flag&&(u==i&&v==i+1),lin[u].push_back(v),lin[v].push_back(u);
	if(flag){
		cout<<"0\n";
		return;
	}
	pre_DFS(1,-1);
	DFS(1,-1); 
	
	int ans=0;
	for(int i=0;i<=n;i++) for(int j=1;j<=n;j++) (ans+=f[1][i][j])%=mod;
	cout<<(ans%mod+mod)%mod<<"\n";
	
//	cout<<line[4]<<" "<<inv[2];
} 
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	JC[0]=1;
	for(int i=1;i<=5000;i++) JC[i]=JC[i-1]*i%mod;
	INV[5000]=qpow(JC[5000],mod-2);
	for(int i=4999;i>=0;i--) INV[i]=INV[i+1]*(i+1)%mod;
	for(int i=1;i<=5000;i++) inv[i]=INV[i]*JC[i-1]%mod;
	
	cin.tie(0)->sync_with_stdio(0);
	cin>>c>>t;
	while(t--) solve();
	return 0;
} 
/*
设g[x][y]表示当前已考虑子节点重链长总和为x,父节点选择长度为y的重链概率
sum[to][k]表示节点to最终选择长度为k的重链概率
sum_val[to][k]表示节点to最终选择长度为k的重链时，其内部轻链贡献的期望 
g[x][y]*sum[to][k]*x/(x+k)=>g[x+k][y]
g[x][0]*sum[to][k]*k%mod*x/(x+k)=>g[x+k][k]
f[x][y]表示当前已考虑子节点重链长总和为x,父节点选择长度为y的重链时，该节点内轻边贡献的期望 
(f[x][y]+sum_val[to][k]+1*siz[to])*sum[to][k]*x/(x+k)=>f[x+k][y](该边未被选为重边)
(f[x][0]*sum[to][k]*k*x/(x+k)+sum_val[to][k]*g[x][0]*x=>f[x+k][k](该边被选为重边) 

先这样吧，优化什么的先不考虑 

去年今日此门中，人面桃花相映红
人面不知何处去，桃花依旧笑春风

按长度->概率的话，只能算出每个点的[长度]概率了
然后我们应该计算出每个对象被选择的概率，
也就是其的概率*(其的长度/包含其的总长度)*该长度对应概率
是可以递推的

每次相当于要从整体中除去一个物体来考虑
这个过程看起来是可逆的
那么我们对于每个节点这么计算一次就可以得到其的相关信息

每个节点贡献的计算次数应该是O(siz)的

总而言之，设f[x][y]表示x节点重链长度为y的概率
中间量g[y]表示现在重链长度之和为y的概率，
每次考虑一个子节点时，逆向消除它的影响，
然后直接将其的结果累加到父节点上

空间略有点影响，但是不大

最后要算结果，其实就是路上的每条边被选择的概率
期望是可以直接加的，
那么直接将概率赋为边权，求到根的边权和即可 

复杂度O(n^3)，期望复杂度O(n^2),容易卡 

刚才发下一个问题，不过O(n^2)的多项式求逆可以解决
反正也没有什么事了，随便吧 

错了

*/ 