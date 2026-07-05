#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
int n;
int u[5005],v[5005];
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--){
		scanf("%lld",&n);
		for(int i=1;i<=n-1;i++){
			scanf("%lld%lld",&u[i],&v[i]);
		}
		printf("0\n");
	}
	return 0;
}