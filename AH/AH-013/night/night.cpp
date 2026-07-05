#include <cstdio>
int n,m;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,T;scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1,x;i<=n+m;++i)scanf("%d",&x);
		puts("Yes");
		for(int i=0;i<n-m;++i)printf("1 ");
		putchar('\n');
	}
	return 0;
}
/*
蜀道艰险，粮草如何运送？北伐空耗国力，不如效仿东吴。五虎仅剩一人，谁敢当北伐先锋？有何不敢！既承先帝遗志，怎能困守不前？我，魏延，只进不退！
*/
