#include<bits/stdc++.h>
using namespace std;
int c,t,id[305],a[100005],b[100005];
char s[305];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	srand(time(0));
	scanf("%d%d",&c,&t);
	while(t--){
		int n,m;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)scanf("%d",&b[i]);
		int fl=0;
		for(int i=1;i<=n;i++){
			if(a[i]!=b[i])fl=1;
		}
		if((!fl)&&n==m){
			printf("Yes\n");
			continue;
		}
		if(n==m){
			printf("No\n");
			continue;
		}
		if(n<m){
			printf("No\n");
			continue;
		}
		printf("Yes\n");
		for(int i=1;i<=n-m;i++)printf("%d ",rand()%2+1);
		printf("\n");
	}
	return 0;
}