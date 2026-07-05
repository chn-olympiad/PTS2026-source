#include <cstdio>
#include <algorithm>
#include <vector>
#include <cstring>
#include <cassert>
#define int long long
using namespace std;

const int md=998244353;
int qmod(int k){
	return k>=md?k-md:k;
}
void read(int &x){
	x=0;
	int f=1;
	char c=getchar();
	while(!('0'<=c && c<='9')){
		if(c=='-'){
			f=-1;
		}
		c=getchar();
	}
	while('0'<=c && c<='9'){
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	x*=f;
}
bool Med;
int powr(int b,int k){
	int res=1;
	for(;k;k>>=1,b=b*b%md){
		if(k&1){
			res=res*b%md;
		}
	}
	return res;
}
int ark[5010][5010];
vector<int> e[5010];
int c,t,n,siz[5010],dp[5010][5010];
int hlp[5010],bas[5010],res[5010];
bool Mbe;
void dfs(int k,int f){
	siz[k]=1;
	for(int i:e[k]){
		if(i!=f){
			dfs(i,k);
			siz[k]+=siz[i];
		}
	}
	if(siz[k]==1){
		dp[k][1]=1;
		return;
	}
	memset(hlp,0,sizeof(hlp));
	hlp[0]=1;
	int cur=0,ext=0;
	for(int i:e[k]){
		if(i!=f){
			for(int l=1;l<=siz[i];l++){
				if(dp[i][l]){
					bas[i]=l;
					break;
				}
			}
			for(int j=cur;~j;j--){
				for(int l=bas[i]+1;l<=siz[i];l++){
					hlp[j+l-bas[i]]=(hlp[j+l-bas[i]]+hlp[j]*dp[i][l])%md;
				}
				hlp[j]=hlp[j]*dp[i][bas[i]]%md;
			}
			cur+=siz[i]-bas[i];
			ext+=bas[i];
		}
	}
//	printf("[HLP %lld]",k);
//	for(int j=0;j<=cur;j++){
//		printf("[%lld]",hlp[j]);
//	}
//	putchar('\n');
	for(int i:e[k]){
		if(i!=f){
			//printf("[%lld %lld]\n",cur-siz[i],siz[i]);
			int coef=powr(dp[i][bas[i]],md-2);
			for(int j=0;j<=cur-siz[i]+bas[i];j++){
				hlp[j]=hlp[j]*coef%md;
				for(int l=bas[i]+1;l<=siz[i];l++){
					hlp[j+l-bas[i]]=(hlp[j+l-bas[i]]+(md-hlp[j])*dp[i][l])%md;
				}
			}
//			printf("[%lld %lld]:",k,i);
//			for(int j=0;j<=cur-siz[i]+bas[i];j++){
//				printf("%lld ",hlp[j]);
//			}
//			putchar('\n');
			ext-=bas[i];
			for(int j=cur-siz[i]+bas[i];~j;j--){
				for(int l=bas[i]+1;l<=siz[i];l++){
					int p=hlp[j]*dp[i][l]%md,q=p*ark[l][j+ext+l]%md;
					dp[k][l+1]=qmod(dp[k][l+1]+q);
					res[i]=qmod(res[i]+q);
					hlp[j+l-bas[i]]=qmod(hlp[j+l-bas[i]]+p);
				}
				hlp[j]=hlp[j]*dp[i][bas[i]]%md;
				int q=hlp[j]*ark[bas[i]][j+ext+bas[i]]%md;
				dp[k][bas[i]+1]=qmod(dp[k][bas[i]+1]+q);
				res[i]=qmod(res[i]+q);
			}
			ext+=bas[i];
		}
	}
}
signed main(){
//	printf("%.2lfMB",(&Med-&Mbe)/1024./1024.);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ark[1][1]=1;
	for(int i=2;i<=5000;i++){
		ark[1][i]=(md-md/i)*ark[1][md%i]%md;
		for(int j=2;j<=i;j++){
			ark[j][i]=qmod(ark[1][i]+ark[j-1][i]);
		}
	}
	read(c);
	read(t);
	while(t--){
		memset(dp,0,sizeof(dp));
		memset(res,0,sizeof(res));
		read(n);
		int u,v;
		for(int i=1;i<n;i++){
			read(u);
			read(v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1,0);
//		for(int i=1;i<=n;i++){
//			printf("[%lld]:",i);
//			for(int j=1;j<=siz[i];j++){
//				printf("%lld ",dp[i][j]);
//			}
//			putchar('\n');
//		}
		int sum=0;
		for(int i=2;i<=n;i++){
			sum=(sum+(md+1-res[i])*siz[i])%md;
		}
		printf("%lld\n",sum);
		for(int i=1;i<=n;i++){
			e[i].clear();
		}
	}
	return 0;
} 
