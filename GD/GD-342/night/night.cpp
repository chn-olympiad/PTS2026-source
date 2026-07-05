#include <bits/stdc++.h>
using namespace std;
#define in(s) freopen(s,"r",stdin)
#define out(s) freopen(s,"w",stdout)

int C,T;
int n,m,z;
int sum1,sum2;

void mian(){
	sum1 = sum2 = 0;
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%d",&z);
		sum1 ^= z;
	}
	for(int i=1;i<=m;i++){
		scanf("%d",&z);
		sum2 ^= z;
	}
	if (sum1 != sum2){
		printf("No\n");
	}else{
		printf("Yes\n\n");
	}
}

int main(){
	in("night.in");
	out("night.out");
	scanf("%d%d",&C,&T);
	while (T--)	mian();
	return 0;
}
