#include <bits/stdc++.h>
using namespace std;
int cc,tt,n,k;
char c[1010];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>cc>>tt;
	while(tt--){
		scanf("%d%d%s",&n,&k,c+1);
		if(cc>=4&&cc<=6){
			int d=n*(n+1)/2-1;
			if(d<=k){
				printf("%s",c+1);
				for(int i=1;i<=k-d;i++) printf("10");
				printf("\n");
			}else printf("Impossible\n");
		}
		if(cc>=7&&cc<=9){
			int d=n*(n+1)/2-1;
		}
	}
	return 0;
}
/*
6 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
*/
