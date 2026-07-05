#include <bits/stdc++.h>

using namespace std;

int c,T;
int n,k;

int a[100010];
int val[3010],dp[3010];
int g[3010],p[3010];

inline void solve(){
	scanf("%d %d",&n,&k);
	for(int i=1;i<=n;++i) scanf("%1d",&a[i]);
	if(c>=4&&c<=6){
		if((n+1)*n/2>k){
			printf("Impossible\n");
			return;
		}
		else if((n+1)*n/2==k){
			for(int i=1;i<=n;++i) printf("%d",a[i]);
			printf("\n");
			return;
		}
		for(int i=1;i<=3000;++i){
			if(i>n) val[i]=(i+i-(n-2))*(n-1)/2;
			else val[i]=(i+1)*i/2;
		}
		for(int i=0;i<=k;++i) dp[i]=1e9;
		dp[0]=-1;
		for(int i=1;i<=3000;++i){
			for(int j=k;j>=val[i];--j){
//				dp[j]=min(dp[j],dp[j-val[i]]+i+1);
				if(dp[j-val[i]]+i+1<dp[j]){
					dp[j]=dp[j-val[i]]+i+1;
					g[j]=j-val[i];
					p[j]=i;
				}
			}
		}
//		cout<<"test:"<<dp[k]<<'\n';
		int nw=g[k],num=p[k];
		int len=0;
		while(nw){
//			cout<<"test:"<<nw<<' '<<num<<'\n';
			for(int i=len+1;i<=len+num;++i) a[i]=0;
			a[len+num+1]=1;
			len+=(num+1);
			num=p[nw];nw=g[nw];
		}
		for(int i=len+1;i<=len+num;++i) a[i]=0;
		len+=num;
		for(int i=1;i<=len;++i) printf("%d",a[i]);
		printf("\n");
		return;
	}
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d %d",&c,&T);
	while(T--) solve();
	return 0;
}
