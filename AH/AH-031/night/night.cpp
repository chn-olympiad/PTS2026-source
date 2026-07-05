#include<bits/stdc++.h>
using namespace std;
long long c,t,i,j;
long long n,m;
long long a[255],b[255];
deque<long long> q;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--){
		scanf("%lld%lld",&n,&m);
		for(i=1;i<=n;i++) scanf("%lld",&a[i]);
		for(i=1;i<=m;i++) scanf("%lld",&b[i]);
		if(n==m){
			long long fl=0;
			for(i=1;i<=n;i++){
				if(a[i]!=b[i]){
					fl=1;
					break;
				}
			}
			if(fl==0){
				printf("Yes\n\n");
			}else{
				printf("No\n");
			}
		}else{
			long long fl=0;
			for(i=0;i<(1ll<<(n-m));i++){
				for(j=1;j<=n;j++) q.push_back(a[j]);
				for(j=1;j<=n-m;j++){
					if(i&(1ll<<(j-1))){
						long long a1=q.back();q.pop_back();
						long long a2=q.back();q.pop_back();
						q.push_front(a1^a2);
					}else{
						long long a1=q.front();q.pop_front();
						long long a2=q.front();q.pop_front();
						q.push_back(a1^a2);
					}
				}
				long long flag=0,z=1;
				while(!q.empty()){
					if(q.front()!=b[z]){
						flag=1;
						break;
					}
					q.pop_front();
					z++;
				}
				while(!q.empty()) q.pop_front();
				if(flag==0){
					fl=1;
					printf("Yes\n");
					for(j=1;j<=n-m;j++){
						if(i&(1ll<<(j-1))){
							printf("2 ");
						}else{
							printf("1 ");
						}
					}
					printf("\n");
					break;
				}
			}
			if(fl==0){
				printf("No\n");
			}
		}
	}
	return 0;
}
