#include <iostream>
using namespace std;
const int N=5100,K=15;
char s[N],t[N];
int c,T,n,k,M;
namespace baoli{
	inline int calc(const int m){
		int ans=0;
		for(int l=1;l<=m;++l)
			for(int r=l,i=1;r<=m && i<=n;++r,++i)
				if(t[r]<s[i]){ans+=m-r+1;break;}
				else if(t[r]>s[i])break;
				else if(i!=n)++ans;
		return ans;
	}
	inline void solve(){
		for(int add=0,m=n;m<=15;++add,++m)
			for(int pre=0,sup=add;pre<=add;++pre,--sup){
				for(int i=1;i<=n;++i)t[pre+i]=s[i];
				for(int s=1<<add;s;--s){
					for(int i=0;i<add;++i)
						t[i<pre?i+1:m-i+pre]='0'+(s>>i&1);
					if(calc(m)==k)return void(M=m);
				}
			}
		return void(M=N+1);
	}
}
namespace SP0{
	int dp[N],f[N];
	inline void solve(){
		for(int i=1;i<=n;++i)t[i]=s[i];
		k-=n*(n+1)/2-1,M=n;
		if(!k) return;
		if(k<0)return void(M=N+1);
		for(int i=1;i<=k;++i)dp[i]=N;
		for(int v=2,w=v*(v-1)/2;v<=n;w+=v,++v)
			for(int i=w;i<=k;++i)
				if(dp[i]>dp[i-w]+v)dp[i]=dp[i-w]+v,f[i]=v;
		for(int i=n-1;i<=k;++i)
			if(dp[i]>=dp[i-(n-1)]+1)dp[i]=dp[i-(n-1)]+1,f[i]=1;
		while(k)
			if(f[k]==1)t[++M]='0',k-=n-1;
			else{
				t[++M]='1';
				for(int i=1;i<f[k];++i)t[++M]='0';
				k-=f[k]*(f[k]-1)/2;
			}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d\n%s",&n,&k,s+1);
		if(c<=3)baoli::solve();
		else if(c<=6)SP0::solve();
		else{printf("Impossible\n");continue;}
		if(M>=N){printf("Impossible\n");continue;}
		for(int i=1;i<=M;++i)putchar(t[i]);
		putchar('\n');
	}
	return 0;
}
