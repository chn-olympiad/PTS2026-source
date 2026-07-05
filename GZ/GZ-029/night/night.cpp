//GZ-029 贵阳市南明区李端棻中学 向一坤 
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
priority_queue<int> q;
int C,T;
int n,m;ll a[807],b[807],xa1[807],xa2[807];
void C_1_2(){
	int ok=0;
	for(int i=0;i<(1<<(n-m));i++){
		int k=i,l=n+1,r=2*n;ll c[807];
		for(int i=1;i<=n;i++) c[i+n]=a[i];
		for(int j=1;j<=(n-m);j++){// 0 0 3 3
			if(k&1) c[r+1]=c[l]^c[l+1],c[l]=c[l+1]=0,l+=2,r+=1; 
			else c[l-1]=c[r]^c[r-1],c[r]=c[r-1]=0,r-=2,l-=1;
			k>>=1;
		}
		ok=1;
		for(int j=l;j<=r;j++){ if(c[j]!=b[j-l+1]){ ok=0;break; } }
		k=i;
		if(ok){
			printf("Yes\n");
			for(int j=1;j<=(n-m);j++){
				int a=(k&1) ? 1 : 2;
				printf("%d ",a);
				k>>=1;
			}
			printf("\n");
			return ;
		}
	}
	printf("No\n");
	return ;
}
void C_3(){
	ll x=0;
	for(int i=n+1;i<=2*n;i++) x^=a[i];
	if(x==b[1]){
		printf("Yes\n");
		for(int i=1;i<=n-1;i++) printf("1 ");
	}
	else printf("No");
	printf("\n");
	return ;
}
void C_456(){
	xa1[0]=xa2[n+1]=0;
	for(int i=0;i<=n;i++){
		for(int j=n+1;j>i;j--){
			if(xa1[i]^xa2[j]==b[1]){
				if(xa1[n]^xa1[i]^xa2[j]==b[2]){
					printf("Yes\n");
					for(int k=1;k<=(n-m);k++) printf("1 ");
					printf("\n");
					return ;
				}
			}
		}
	}
	printf("No\n");
	return ;
}
int main(){//O(Tn^3)
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		memset(xa1,0,sizeof(xa1));memset(xa2,0,sizeof(xa2));
		for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
		for(int i=1;i<=n;i++) xa1[i]=xa1[i-1]^a[i];
		for(int i=n;i>0;i--) xa2[i]=xa2[i+1]^a[i];
		for(int i=1;i<=m;i++) scanf("%lld",&b[i]);
		if(C==1||C==2) C_1_2();
		else if(m==1) C_3();
		else if(m==2) C_456();
		else printf("No\n");
	}
	return 0;
}
