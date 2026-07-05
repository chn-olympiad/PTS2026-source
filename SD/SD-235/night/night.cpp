#include<bits/stdc++.h>
#define gt getchar
#define pt putchar
#define fst first
#define scd second
#define pb push_back
#define eb emplace_back
#define SZ(s) ((int)s.size())
#define all(s) s.begin(),s.end()
typedef long long ll;
typedef double db;
typedef long double ld;
typedef unsigned long long ull;
typedef unsigned int uint;
const int N=255;
using namespace std;
typedef pair<int,int> pii;
template<class T,class I> inline bool chkmax(T &a,I b){return a<b?a=b,1:0;}
template<class T,class I> inline bool chkmin(T &a,I b){return a>b?a=b,1:0;}
inline bool __(char ch){return ch>=48&&ch<=57;}
template<class T> inline void read(T &x){
	x=0;bool sgn=0;char ch=gt();
	while(!__(ch)) sgn|=(ch=='-'),ch=gt();
	while(__(ch)) x=(x<<1)+(x<<3)+(ch&15),ch=gt();
	if(sgn) x=-x;
}
template<class T,class ...I> inline void read(T &x,I &...x1){
	read(x);
	read(x1...);
}
template<class T> inline void print(T x){
	static char stk[70];short top=0;
	if(x<0) pt('-');
	do{stk[++top]=((x<0)?(-(x%10)+48):(x%10+48)),x/=10;}while(x);
	while(top) pt(stk[top--]);
}
template<class T> inline void printsp(T x){
	print(x);
	putchar(' ');
}
template<class T> inline void println(T x){
	print(x);
	putchar('\n');
}
int c,T,n,m,a[N],b[N];
namespace Sub1{
	deque<int> dq;
	inline void solve(){
		for(int s=0;s<(1<<(n-m));++s){
			dq.clear();
			for(int i=1;i<=n;++i) dq.pb(a[i]);
			for(int i=0;i<n-m;++i){
				if(!((s>>i)&1)){
					int x=dq.front(); dq.pop_front();
					int y=dq.front(); dq.pop_front();
					dq.pb(x^y); 
				}else{
					int x=dq.back(); dq.pop_back();
					int y=dq.back(); dq.pop_back();
					dq.push_front(x^y);
				}
			}
			bool flg=1;
			for(int i=0;i<m;++i) flg&=(dq[i]==b[i+1]);
			if(flg){
				printf("Yes\n");
				for(int i=0;i<n-m;++i) printsp(((s>>i)&1)+1);
				pt('\n');
				return;
			}
		}
		printf("No\n");
	}
}
namespace Sub2{
	inline void solve(){
		int s=0;
		for(int i=1;i<=n;++i) s^=a[i];
		if(s==b[1]){
			printf("Yes\n");
			for(int i=1;i<=n-m;++i) printsp(1);
			pt('\n');
		}else{
			printf("No\n");
		}
	}
}
namespace Sub3{
	int f[N][N][2],s[N];
	void outp(int x,int y,int o){
		if(x+y<=1) return;
		printsp(f[x][y][o]);
		if(f[x][y][o]==1) outp(x-2,y+1,o);
		else outp(x+1,y-2,o);
	}
	inline void solve(){
		memset(f,-0x3f,sizeof(f));
		f[0][0][0]=f[0][0][1]=f[1][0][0]=f[0][1][1]=0;
		for(int i=2;i<=n;++i){
			for(int j=0;j<=i;++j){
				int x=j,y=i-j;
				for(int o:{0,1}){
					if(x>=2&&f[x-2][y+1][o]>=0) f[x][y][o]=1;
					if(y>=2&&f[x+1][y-2][o]>=0) f[x][y][o]=2;
				}
			}
		}
		for(int i=1;i<=n;++i) s[i]=s[i-1]^a[i];
		if(s[n]!=(b[1]^b[2])){
			printf("No\n");
			return;
		}
		for(int l=1;l<=n;++l){
			for(int r=l;r<=n;++r){
				auto pr1=[&](int p,int q){
					printf("Yes\n");
					outp(l-1,n-r,p),outp(0,r-l+1,q);
					pt('\n');
				};
				auto pr2=[&](int p,int q){
					printf("Yes\n");
					outp(l-1,n-r,p),outp(r-l+1,0,q);
					pt('\n');
				};
				int x=s[r]^s[l-1];
				if(f[l-1][n-r][0]>=0){
					if(x==b[2]&&f[0][r-l+1][1]>=0) return pr1(0,1);
					if(x==b[1]&&f[0][r-l+1][0]>=0) return pr1(0,0);
				}
				if(f[l-1][n-r][1]>=0){
					if(x==b[1]&&f[r-l+1][0][0]>=0) return pr2(1,0);
					if(x==b[2]&&f[r-l+1][0][1]>=0) return pr2(1,1);
				}
			}
		}
		printf("No\n");
	}
}
namespace Sub4{
	inline void solve(){
		int X=0,Y=0;
		for(int i=1;i<=n;++i) X^=a[i];
		for(int i=1;i<=m;++i) Y^=b[i];
		if(X==Y){
			printf("Yes\n");
			for(int i=1;i<=n-m;++i) printsp(1);
			pt('\n');
		}else{
			printf("No\n");
		}
	}
}
inline void solve(){
	read(n,m);
	for(int i=1;i<=n;++i) read(a[i]);
	for(int i=1;i<=m;++i) read(b[i]);
	if(c<=2) Sub1::solve();
	else if(c==3) Sub2::solve();
	else if(c<=6) Sub3::solve();
	else Sub4::solve();
}
#define file(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
signed main(){
	file("night");
	read(c,T);
	while(T--) solve();
	return 0;
}
