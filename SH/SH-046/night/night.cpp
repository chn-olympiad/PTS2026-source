#include<bits/stdc++.h>
using namespace std;
#define N 256
int tid,T;
int n,m,a[N],b[N];
void work(){
	scanf("%d%d",&n,&m);
	int asum=0,bsum=0;
	for(int i=1;i<=n;++i)scanf("%d",&a[i]),asum^=a[i];
	for(int i=1;i<=m;++i)scanf("%d",&b[i]),bsum^=b[i];
	if(asum!=bsum){puts("No");return;}
	if(m==1){
		puts("Yes");
		for(int i=1;i<=n-m;++i)printf("%d%c",1,i==n-m?'\n':' ');
		return;
	}
	if(tid<=2){ // n,m<=16
		return;
	}
	if(7<=tid&&tid<=11){ // B
		if((n-m)%3!=0){puts("No");return;}
		//for(int i=n,j=m;j>4;)
		return;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&tid,&T);
	while(T--)work();
	return 0;
}
