#include<bits/stdc++.h>
using namespace std;
#define ll long long 
#define mod 998244353
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n,m;
		int x;
		scanf("%d%d",&n,&m);
		int ls=0,rs=0;
		for(int i=1;i<=n;i++){
			scanf("%d",&x);
			ls^=x;
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&x);
			rs^=x;
		}
		if(ls!=rs){
			printf("No\n");
			continue;
		}
		printf("Yes\n");
		for(int i=1;i<=n-m;i++){
			printf("2 ");
		}printf("\n");
	}
	return 0;
} 
