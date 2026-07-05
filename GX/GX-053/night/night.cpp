#include<iostream>
#include<algorithm>
#include<queue>
auto III=freopen("night.in","r",stdin);
auto OOO=freopen("night.out","w",stdout);
auto SSS=std::cin.tie(0)->sync_with_stdio(0);
#define LL long long
#define vec vector
#define pb push_back
#define SIZ(x) (x).size()
#define ALL(x) begin(x), end(x)
#define RNG(x,l,r) &(x)[l], 1 + &(x)[r]
#define rep(i,l,r) for(int i=(l), i##_=(r); i<=i##_; i++)
#define per(i,l,r) for(int i=(l), i##_=(r); i>=i##_; i--)
using namespace std;

constexpr int N=250+5;
int n,m;
int a[N],b[N];

void clear(){

}

namespace bf{

void main(){
	int c=n-m;
	rep(s,0,(1<<c)-1){
		static int d[N];
		int l=n+1, r=n+n;
		copy(RNG(a,1,n),&d[l]);
		rep(i,0,c-1){
			if(s>>i&1^1){
				d[++r] = d[l] ^ d[l+1];
				l+=2;
			}else{
				d[--l] = d[r] ^ d[r-1];
				r-=2;
			}
		}
		// cout<<s<<": ";rep(i,l,r) cout<<d[i]<<' ';cout<<endl;
		rep(i,l,r){
			if(d[i]!=b[i-l+1]){
				goto NO;
			}
		}
		cout<<"Yes\n";
		rep(i,0,c-1) cout<<(s>>i&1)+1<<' ';
		cout<<'\n';
		return;
		NO:;
	}
	cout<<"No\n";
}
}

namespace m1{
void main(){
	int x=0;
	rep(i,1,n) x^=a[i];
	if(x==b[1]){
		cout<<"Yes\n";
		rep(i,1,n-m) cout<<1<<' ';
		cout<<'\n';
	}else{
		cout<<"No\n";
	}
}
}

// namespace m2{
// void main(){
// 	static int s[N];
// 	rep(i,1,n) s[i] = s[i-1] ^ a[i];
// 	rep(l,1,n){
// 		rep(r,l,n){
// 			if(l==2 && r==n-1) continue;
// 			int t1 = s[r]^s[l-1];
// 			int t2 = s[n]^t1;
// 			int c=r-l+1;
// 			if(t1==b[1] && t2==b[2]){
// 				cout<<"Yes\n";
// 				rep(i,1,l-2){

// 				}
// 			}
// 		}
// 	}
// }	
// }

namespace sB{
int f[N][N],frm[N][N];
void go(int i,int j){
	if(i<=3) return;
	// cout<<endl<<"----------"<<i<<' '<<j<<endl;
	int l=0, r=i-frm[i][j];
	while(r!=0){
		int k=l/2;
		rep(_,1,k) cout<<1<<' ';
		l-=2*k;
		r+=k;
		// cout<<endl<<l<<' '<<r<<endl;

		k=r/2;
		rep(_,1,k) cout<<2<<' ';
		r-=2*k;
		l+=k;
		// cout<<endl<<l<<' '<<r<<endl;
	}
	// cout<<endl;
	go(frm[i][j], j-1);
	// cout<<endl<<"----------"<<i<<' '<<j<<endl;
	// cout<<endl;
	while(!(l==0&&r==1)){
		int k=l/2;
		rep(_,1,k) cout<<1<<' ';
		l-=2*k;
		r+=k;
		// cout<<endl<<l<<' '<<r<<endl;

		k=r/2;
		rep(_,1,k) cout<<2<<' ';
		r-=2*k;
		l+=k;
		// cout<<endl<<l<<' '<<r<<endl;
	}
}
void main(){
	static int s[N];
	rep(i,1,n) s[i] = s[i-1] ^ a[i];
	fill(*f,*end(f),0);
	fill(*frm,*end(frm),0);
	f[3][3]=1;
	rep(i,4,n){
		rep(j,4,m){
			for(int k=1; i-k>=3; k+=3){
				if((s[i]^s[i-k])==b[j]){
					if(f[i-k][j-1]){
						f[i][j]=1;
						frm[i][j]=i-k;
					}
				}
			}
		}
		// cout<<i<<": ";rep(j,4,m) cout<<f[i][j]<<' ';cout<<endl;
	}
	if(!f[n][m]){
		cout<<"No\n";
	}else{
		cout<<"Yes\n";
		go(n,m);
		cout<<'\n';
	}
}
}

signed main(){
	signed tid,cse; for(cin>>tid>>cse; cse--; clear())[&](){
		cin>>n>>m;
		rep(i,1,n) cin>>a[i];
		rep(i,1,m) cin>>b[i];

		if(n<=16)
			return bf::main();
		if(m==1)
			return m1::main();
		if(7<=tid && tid<=11)
			return sB::main();
	}();
}
