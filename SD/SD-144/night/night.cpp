#include<bits/stdc++.h>
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef unsigned __int128 ulll;
typedef double db;
typedef long double ld;
#define fir first
#define sec second
#define pb push_back
#define ppc __builtin_popcountll
using namespace std;
void rd(){}
template<typename T,typename ...U> void rd(T &x,U &...arg){
	x=0;int f=1,c=getchar();
	while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9') x=x*10+c-48,c=getchar();
	x*=f;rd(arg...);
}

inline ull at(ull s,int i){return (s>>i)&1;}

const int maxn=255;

int testid,N,M,a[maxn],b[maxn];

namespace sub1{
const int D=20;
int c[maxn];
void __main(){
	cerr<<"sub1\n";

	for(int s=0;s<(1<<(N-M));s++){
		for(int i=1;i<=N;i++) c[i+D]=a[i];
		int l=D+1,r=D+N;
		for(int i=0;i<N-M;i++){
			if(at(s,i)){
				c[--l]=c[r]^c[r-1];
				r-=2;
			}
			else{
				c[++r]=c[l]^c[l+1];
				l+=2;
			}
		}
		bool flag=1;
		for(int i=1;i<=M;i++){
			flag&=b[i]==c[l-1+i];
		}
		if(flag){
			puts("Yes");
			for(int i=0;i<N-M;i++){
				printf("%d%c",at(s,i)?2:1," \n"[i==N-M-1]);
			}
			return;
		}
	}
	puts("No");
}
}//namespace sub1

namespace sub2{
void __main(){
	cerr<<"sub2\n";

	int s=0;
	for(int i=1;i<=N;i++) s^=a[i];
	if(s==b[1]){
		puts("Yes");
		for(int i=1;i<N;i++) printf("1%c"," \n"[i==N-1]);
	}
	else{
		puts("No");
	}
}
}//namespace sub2

//namespace sub3{
//bool f[maxn][maxn][2],g[maxn][maxn][2];
//int s[maxn];
//void __main(){
//	cerr<<"sub3\n";
//
//	for(int i=1;i<=N;i++) s[i]=s[i-1]^a[i];
//
//	for(int s=1;s<=N;s++){
//		for(int i=0,j=s;i<=s;i++,j--){
//			for(int o:{0,1}){
//				if(min(i,j)==0&&max(i,j)==1){
//					f[i][j][o]=o==j;
//					continue;
//				}
//				if(i>=2&&f[i-2][j+1][o]){
//					f[i][j][o]=1;
//					g[i][j][o]=0;
//				}
//				if(j>=2&&f[i+1][j-2][o]){
//					f[i][j][o]=1;
//					g[i][j][o]=1;
//				}
//			}
//		}
//	}
//	for(int i=0;i<=N;i++){
//		for(int j=0;j<=N;j++){
//			cerr<<f[i][j][0]<<f[i][j][1]<<" ";
//		}
//		cerr<<"\n";
//	}
//}
//}//namespace sub3

void __main(){
	rd(N,M);
	for(int i=1;i<=N;i++) rd(a[i]);
	for(int i=1;i<=M;i++) rd(b[i]);

	if(testid<=2) sub1::__main();
	else if(testid==3) sub2::__main();
//	else if(testid<=6) sub3::__main();
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	int T;rd(testid,T);
	while(T--) __main();
	return 0;
}

