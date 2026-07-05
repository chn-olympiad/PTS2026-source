#include<stdio.h>
#include<queue>
#define M 252
using namespace std;
int C,n,m,A[M],B[M];
int Q[M*2],ql,qr;
inline void solve1(){
	for(int i=0;i<(1<<n-m);++i){
		ql=M,qr=M-1;
		for(int j=1;j<=n;++j) Q[++qr]=A[j];
		for(int j=0;j<n-m;++j){
			if(i>>j&1){
				int a=Q[ql++],b=Q[ql++];
				Q[++qr]=a^b;
			}else{
				int a=Q[qr--],b=Q[qr--];
				Q[--ql]=a^b;
			}
		}
		bool fl=1;
		for(int j=1;j<=m&&fl;++j) fl&=Q[ql+j-1]==B[j];
		if(fl){
			puts("Yes");
			for(int j=0;j<n-m;++j) printf("%d ",2-(i>>j&1));
			puts("");
			return;
		}
	}
	puts("No");
}
inline void solve(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i) scanf("%d",A+i);
	for(int i=1;i<=m;++i) scanf("%d",B+i);
	if(1<=C&&C<=2) solve1();
	else if(C==3){
		int s=0;
		for(int i=1;i<=n;++i) s^=A[i];
		if(s!=B[1]) puts("No");
		else{
			puts("Yes");
			for(int i=1;i<=n-m;++i) printf("%d ",1);
			puts("");
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T;scanf("%d%d",&C,&T);
	while(T--) solve();
}