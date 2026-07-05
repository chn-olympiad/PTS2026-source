#include<iostream>
#include<cstdio>
#include<cstring>
#define ll long long
using namespace std;
ll C,T,	n,k,z[3006],dp[3005],sg[3005],dy[3005];
string s,t;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	while(T--){
		memset(dp,0x2f,sizeof(dp));
		scanf("%lld%lld",&n,&k);
		cin>>s;
		if(C>=4&&C<=6){
			dp[0]=1;
			for(ll i=1;i<=n-1;i++){
				z[i]=(i*(i+1)/2);
				for(ll j=z[i];j<=3000;j++){
					if(dp[j-z[i]]+i+1<dp[j]){
						dp[j]=dp[j-z[i]]+i+1;
						sg[j]=j-z[i];
						dy[j]=i;
					}
				}
			}
			for(ll i=n;i<=3000;i++){
				z[i]=z[i-1]+n-1;
				for(ll j=z[i];j<=3000;j++){
					if(dp[j-z[i]]+i+1<dp[j]){
						dp[j]=dp[j-z[i]]+i+1;
						sg[j]=j-z[i];
						dy[j]=i;
					}
				}
			}
			if(n==1||z[n]>k){
				 printf("Impossible\n");
				 continue;
			}
			while(k){
				for(ll i=1;i<=dy[k];i++){
					printf("0");
				}
				k=sg[k];
				if(k)printf("1");
			}
			printf("\n");
		}
		if(C>=7&&C<=9){
			
		}
	}
	return 0;
} 
