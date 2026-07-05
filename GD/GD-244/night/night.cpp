#include<iostream>
#include<cstdio>
#define ll long long
using namespace std;
ll n,m,C,T,a[505],b[505],w[505];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	while(T--){
		scanf("%lld%lld",&n,&m);
		ll ddd=3;
		for(ll i=1;i<=n;i++){
			scanf("%lld",&a[i]);
		}
		for(ll i=1;i<=m;i++){
			scanf("%lld",&b[i]);
		}
		ll qz=0,p=0,gs=0;
		for(ll i=4;i<=n;i++){
			qz=qz^a[i];
			gs++;
			if(qz==b[ddd+1]){
				if((gs-1)%3){
					p=1;break;
				}
				ddd++;
				w[ddd]=i;
				qz=gs=0;
			}
		}
		if(qz||(ddd<m)||p){
			printf("No\n");
		}
		else {
			printf("Yes\n");
			for(ll i=m;i>3;i--){
				ll ds=w[i]-w[i-1];
				while(ds>4){
					printf("2 2 1 ");
					ds-=3;
				}
				printf("2 2 ");
			}
			for(ll i=m;i>3;i--){
				printf("1 ");
			}
			puts("");
		}
	}
	return 0;
}
