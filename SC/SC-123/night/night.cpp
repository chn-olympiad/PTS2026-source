#include<cstdio>
const int N=1e6+5;
int n,m;
int c,t;
int a[N];
int b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d", &c, &t);
	while(t--){
		scanf("%d%d", &n, &m);
		int xra=0,xrb=0;
		for(int i=1;i<=n;++i){
			scanf("%d", &a[i]);
			xra^=a[i];
		}for(int i=1;i<=m;++i){
			scanf("%d", &b[i]);
			xrb^=b[i];
		}if(xra!=xrb){
			puts("No");
		}else{
			puts("Yes");
			for(int i=1;i<=n-m;++i){
				printf("%d ", i);
			}puts("");
		}
	}
	return 0;
}