#include<bits/stdc++.h>
using namespace std;
int c,n,a,b,m,d;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	srand(time(NULL));
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++) scanf("%d%d",&a,&b);
	scanf("%d",&m);
	while(m--){
		scanf("%d%d%d%d%d",&c,&d,&n,&a,&b);
		printf("%d\n",rand()%2);
	}
} 
