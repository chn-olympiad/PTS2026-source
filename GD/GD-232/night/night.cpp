#include<iostream>
#include<cstdio>
using namespace std;
int n,m;
const int MAXN=1e6+5;
int a[MAXN],b[MAXN];
int ta[MAXN],ql,qr;
void did(){
	scanf("%d%d",&n,&m);
	int x=0,y=0;
	for(int i=1;i<=n;i++){scanf("%d",&a[i]);x^=a[i];}
	for(int i=1;i<=m;i++){scanf("%d",&b[i]);y^=b[i];}
	if(x!=y){
		printf("No\n");return ;
	}
	if(m==1){
		printf("Yes\n");
		for(int i=1;i<n;i++){
			printf("1 ");
		}
		printf("\n");
		return ;
	}
	if(n<=20){
		int ans=-1;
		for(int i=0;i<(1<<(n-m));i++){
			ql=n,qr=n*2-1;
			for(int j=1;j<=n;j++){
				ta[ql+j-1]=a[j];
			}
			for(int j=0;j<n-m;j++){
				if(i>>j&1){
					qr++;
					ta[qr]=ta[ql]^ta[ql+1];
					ql+=2;
				}else{
					ql--;
					ta[ql]=ta[qr]^ta[qr-1];
					qr-=2;
				}
			}
			bool fl=true;
			for(int j=ql;j<=qr;j++)fl&=(ta[j]==b[j-ql+1]);
			if(fl){
				ans=i;break;
			}
		}
		if(ans!=-1){
			printf("Yes\n");
			for(int i=0;i<n-m;i++){
				printf("%d ",2-(ans>>i&1));
			}printf("\n");
		}else{
			printf("No\n");
		}
		return ;
	}
	printf("Yes\n");
	for(int i=1;i<=n-m;i++){
		printf("1 ");
	}printf("\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	scanf("%d%d",&c,&T);
	while(T--){
		did();
	}	
}
