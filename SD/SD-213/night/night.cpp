#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pii=pair<int,int>;
using ull=unsigned long long;
inline void read(int &a){
	a=0;register char c=getchar();bool ff=0;
	while(c<'0'||'9'<c){if(c=='-') ff=1;c=getchar();}
	while('0'<=c&&c<='9'){a=(a<<3)+(a<<1)+(c^48);c=getchar();}
	if(ff) a=-a;
}
const int N=255;
int a[N],b[N];
void solve1(){
	int n,m;read(n);read(m);for(int i=1;i<=n;i++) read(a[i]);for(int i=1;i<=m;i++) read(b[i]);
	int x=0,y=0;for(int i=1;i<=n;i++) x^=a[i];for(int i=1;i<=m;i++) y^=b[i];
	if(x==y){
		printf("Yes\n");
		while(n>m){putchar('1');putchar(' ');n--;}
		putchar('\n');
	}
	else printf("No\n");
}
int ss[N];
void solve2(){
	int n,m;read(n);read(m);for(int i=1;i<=n;i++) read(a[i]);for(int i=1;i<=m;i++) read(b[i]);
	int x=0,y=0;for(int i=1;i<=n;i++) x^=a[i];for(int i=1;i<=m;i++) y^=b[i];
	if(x!=y){printf("No\n");return ;}
	ss[0]=0;for(int i=1;i<=n;i++) ss[i]=ss[i-1]^a[i];
	bool ff=0;
	for(int i=1;i<=n;i++) for(int j=i;j<=n;j++){
		if((ss[j]^ss[i-1])==b[1]){
			if(i%3!=0&&j%3==0){
				ff=1;
			}
		}
		if((ss[j]^ss[i-1])==b[2]){
			if(i%3==0&&j%3!=0){
				ff=1;
			}
		}
	}
	if(ff){
		printf("Yes\n");
		while(n>m){putchar('1');putchar(' ');n--;}
		putchar('\n');
	}
	else printf("No\n");
}
int main(){
//	int _=clock();
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T=1,c;
	read(c);read(T);
	while(T--){
//		solve2();
		if(c==3) solve1();
		else solve2();
	}
//	cerr<<clock()-_<<'\n';
	return 0;
}
