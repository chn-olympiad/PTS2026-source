#include<bits/stdc++.h>
using namespace std;
//#define int long long
const int cL=(1<<15)+10;
int cLen=1<<15;
char obuf[cL],buf[cL],*O=obuf,*p1=buf,*p2=buf;
#define gc getchar()
#define pc(x) putchar(x)
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,cL,stdin),p1==p2)?EOF:*p1++)
#define flush() (fwrite(obuf,1,O-obuf,stdout),O=obuf)
#define putchar(x) (O-obuf==cLen&&(flush(),0)?:*O++=x)
#define rd read()
int read(int u=0,char c=getchar(),bool f=false){
	for(;!isdigit(c);c=getchar()) f|=c=='-';
	for(;isdigit(c);c=getchar()) u=(u<<1)+(u<<3)+(c^'0');
	return f?-u:u;
}void wt(int x){
	if(x<0) pc('-'),x=-x;
	if(x>9) wt(x/10);
	pc((x%10)^'0');
}void wt(int x,char c){wt(x),putchar(c);}
const int N=5010,mod=998244353;
#define addmod(x,y) ((x+=y,x>=mod)&&(x-=mod))
//int n,dp[N][N],f[N][N],sz[N],h[N];
//vector<int>e[N];
//void dfs(int x,int fa){
//	sz[x]=h[x]=1;dp[1][1]=1;
//	for(int i:e[x]) if(i!=fa){
//		dfs(i,x);
//		for(int j=1;j<=sz[x];j++)
//			for(int k=2;k<=sz[i];k++)
//				dp[j+k-1][k]=(dp[j+k-1][k]+1ll*dp[j][1]*f[i][k-1])%mod;
//		for(int j=1;j<=sz[x];j++)
//			for(int k=2;k<=sz[i];k++)
//				for(int s=1;s<=sz[x];s++)
//					dp[j+k][s]=(dp[j+k][s]+1ll*dp[j][s]*f[i][k]%mod*(k-1)%mod*sz[i])%mod;
//		sz[x]+=sz[i];h[x]=max(h[x],h[i]+1);
//	}
//	for(int j=1;j<=sz[x];j++)
//		for(int k=2;k<=sz[x];k++)
//			addmod(f[i][k],dp[j][k]),dp[j][k]=0;
//}
int n,dp[N][N],tmp[N],sz[N],h[N],ans,inv[N];vector<int>e[N];
void dfs(int x,int fa){
	sz[x]=1;h[x]=1;int sum=0;
	for(int i:e[x]) if(i!=fa) dfs(i,x),sz[x]+=sz[i],h[x]=max(h[x],h[i]+1);
	for(int i:e[x]) if(i!=fa){
		for(int i=0;i<=sz[x];i++) tmp[i]=0;tmp[1]=1;sum=1;
		for(int j:e[x]) if(j!=i&&j!=fa){
			for(int k=sum;k>=1;k--){
				for(int s=1;s<=sz[j];s++)
					tmp[k+s]=(tmp[k+s]+1ll*tmp[k]*dp[j][s])%mod;
				tmp[k]=0;
			}
			sum+=sz[j]; 
		}//cout<<x<<" "<<i<<" "<<tmp[2]<<" "<<sum<<endl;
		for(int j=1;j<=sum;j++)
			for(int k=1;k<=h[i];k++)
				dp[x][k+1]=(dp[x][k+1]+1ll*tmp[j]*dp[i][k]%mod*k%mod*inv[j+k-1])%mod,
				ans=(ans+1ll*tmp[j]*dp[i][k]%mod*k%mod*inv[j+k-1]%mod*(sum-1))%mod;
	}if(e[x].size()==1&&x!=1) dp[x][1]=1;
}
void work(){
	n=rd;ans=0;
	if(n==1) return wt(1,'\n'),void();
	for(int i=1;i<n;i++){
		int u=rd,v=rd;
		e[u].push_back(v);
		e[v].push_back(u);
	}dfs(1,0);
	wt(ans,'\n');
	for(int i=1;i<=n;i++)
		for(int j=1;j<=sz[i];j++)
			dp[i][j]=0;
	for(int i=1;i<=n;i++) e[i].clear();
}
main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[0]=inv[1]=1;
	for(int i=2;i<=5000;i++) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod; 
	int c=rd,T=rd;while(T--) work();
	return flush(),0;
}/*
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
665496328
549034400
*/
