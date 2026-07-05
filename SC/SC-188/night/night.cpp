#include<bits/stdc++.h>
using namespace std;
int tx,t,n,m,lp,a[255],b[255],x,ans;
bool f;
deque<int>q;
template<typename T> inline void read(T& x){
	x=0;char c=getchar();
	while(!isdigit(c))c=getchar();
	while(isdigit(c)){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(tx),read(t);
	if(tx<=2){
		while(t--){
			read(n),read(m);
			for(int i=1;i<=n;i++){
				read(a[i]);
			}
			for(int i=1;i<=m;i++){
				read(b[i]);
			}
			lp=(1<<n-m)-1;
			for(int i=0;i<=lp;i++){
				q.clear();
				for(int j=0;j<n;j++){
					q.emplace_back(a[j+1]);
				}
				for(int j=0;j<n-m;j++){
					if((i>>j)&1){
						x=q.front();
						q.pop_front();
						x^=q.front();
						q.pop_front();
						q.emplace_back(x);
					}else{
						x=q.back();
						q.pop_back();
						x^=q.back();
						q.pop_back();
						q.emplace_front(x);
					}
				}
				f=1;
				for(int j=0;j<m;j++){
					if(q[j]!=b[j+1]){
						f=0;
						break;
					}
				}
				if(f){
					ans=i;
					break;
				}
			}
			if(f){
				printf("Yes\n");
				for(int i=0;i<n-m;i++){
					if(ans&1){
						printf("1 ");
					}else{
						printf("2 ");
					}
					ans>>=1;
				}
				printf("\n");
			}else{
				printf("No\n");
			}
		}
	}else if(tx<=3){
		while(t--){
			read(n),read(m);
			x=0;
			for(int i=1;i<=n;i++){
				read(a[i]);
				x^=a[i];
			}
			for(int i=1;i<=m;i++){
				read(b[i]);
			}
			if(x==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++){
					printf("1 ");
				}
				printf("\n");
			}else{
				printf("No\n");
			}
		}
	}
	return 0;
}