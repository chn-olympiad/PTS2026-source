#include<bits/stdc++.h>
using namespace std;
const int N=5010,mo=998244353;
int n,m,t,c,f;
int a[N],b[N],p[N];
int check(int s){
	int l=1,r=n;
	for(int i=1;i<=n;i++)p[i]=a[i];
	for(int i=1;i<=n-m;i++){
		if((s>>i-1)&1)p[l-1]=p[r]^p[r-1],l--,r-=2;
		else p[r+1]=p[l]^p[l+1],l+=2,r++;
	}//cout<<l<<'*'<<r<<endl;
	for(int i=1;i<=m;i++){//cout<<p[l+i-1]<<' ';
		if(p[l+i-1]!=b[i])return 0;
	}//cout<<endl;
	return 1;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		if(m==1){
			for(int i=2;i<=n;i++){
				a[1]^=a[i];
			}
			if(a[1]!=b[1]){
				printf("No\n");
			}else{
				printf("Yes\n");
				for(int i=1;i<n;i++)printf("1 ");
				printf("\n");
			}
		}else{
			f=1;
			for(int i=0;i<(1<<n-m);i++){
				if(check(i)){
					f=0;
					printf("Yes\n");
					for(int j=1;j<=n-m;j++){
						if((i>>j-1)&1)printf("2 ");
						else printf("1 ");
					}
					printf("\n");
					break;
				}
			}
//			cout<<check(20)<<endl;
			if(f)printf("No\n");
		}
	}
	return 0;
}
