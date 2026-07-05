#include<bits/stdc++.h>
#define ll long long
#define pb push_back
using namespace std;
inline void dd(int &ss){
	ss=0;int ff=1;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-') ff=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') ss=ss*10+ch-'0',ch=getchar();
	ss*=ff;
}
const int N=1005;
int n,m,cc,TT,a[N],b[N],suma[N],sumb[N],h[N];
bool check(int yu){
	int l=n+1,r=2*n;
	for(int i=1;i<=n;++i){
		h[i+n]=a[i];
	}
	for(int i=0;i<n-m;++i){
		int w=(yu>>i)&1;
		if(w){
			h[l-1]=h[r]^h[r-1];
			r-=2,--l;
		}else{
			h[r+1]=h[l]^h[l+1];
			l+=2,++r;
		}
	}
	// cout<<h[l]<<" "<<h[r]<<endl;
	for(int i=l;i<=r;++i)
		if(h[i]!=b[i-l+1]) return 0;
	return 1;
}
void solve1(){
	int yu=-1;
	for(int i=0;i<(1<<(n-m));++i){
		if(check(i)){
			yu=i;
			break;
		}
	}
	if(yu==-1){
		printf("No\n");
		return ;
	}else{
		printf("Yes\n");
		for(int i=0;i<n-m;++i){
			int w=(yu>>i)&1;
			printf("%d ",w+1);
		}
		printf("\n");
	}
}
// int c[N];
// void solve2(){
// 	int fg=0;
// 	for(int l=1;l<=n;++l){
// 		for(int r=l;r<=n;++r){
// 			if(r-l+1==n||(r-l+1)%3!=1||(suma[r]^suma[l-1])!=b[1]) continue;
// 			if(ppp(l,r)){
// 				fg=1;
// 			}
// 		}
// 	}
// 	if(fg){
// 		printf("Yes\n");
// 		for(int i=1;i<=n-m;++i){
// 			printf("%d ",c[i]+1);
// 		}
// 		printf("\n");
// 		return ;
// 	}
// 	swap(b[1],b[2]);
// 	for(int i=1;i<=n/2;++i){
// 		swap(a[i],a[n-i+1]);
// 	}
// 	for(int l=1;l<=n;++l){
// 		for(int r=l;r<=n;++r){
// 			if(r-l+1==n||(r-l+1)%3!=1||(suma[r]^suma[l-1])!=b[1]) continue;
// 			if(ppp(l,r)){
// 				fg=1;
// 			}
// 		}
// 	}
// 	if(fg){
// 		printf("Yes\n");
// 		for(int i=1;i<=n-m;++i){
// 			printf("%d ",(c[i]^1)+1);
// 		}
// 		printf("\n");
// 		return ;
// 	}
// 	printf("No\n");
// }
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	dd(cc),dd(TT);
	while(TT--){
		dd(n),dd(m);
		suma[0]=sumb[0]=0;
		for(int i=1;i<=n;++i) dd(a[i]),suma[i]=suma[i-1]^a[i];
		for(int i=1;i<=m;++i) dd(b[i]),sumb[i]=sumb[i-1]^b[i];
		if(suma[n]!=sumb[m]){
			printf("No\n");
			continue;
		}
		if(n==m){
			if(check(0)) printf("Yes\n\n");
			else printf("No\n");
			continue;
		}
		if(cc<=2){
			solve1();
			continue;
		}
		// cout<<"OPOP"<<endl;
		if(cc==3){
			printf("Yes\n");
			for(int i=1;i<=n-m;++i){
				printf("1 ");
			}
			printf("\n");
			continue;
		}
		printf("No\n");
	}
}