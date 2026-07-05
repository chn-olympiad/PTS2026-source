#include<iostream>
#include<algorithm>
#include<queue>
#include<bitset>
auto III=freopen("string.in","r",stdin);
auto OOO=freopen("string.out","w",stdout);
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

constexpr int N=200+5;
int n,k;
string s;

void clear(){

}

namespace bf{

string sol(int m){
	rep(tt,0,(1<<m)-1){
		string t(m,'0');
		rep(i,0,m-1) if(tt>>i&1) t[i]='1';

		rep(i,0,m-1){
			int r=i+n-1;
			if(r>=m) break;
			if(t.substr(i,n)==s){
				goto OK;
			}
		}
		continue;
		OK:;

		vec<string> ls;
		rep(i,0,m-1){
			rep(c,1,m){
				int r=i+c-1;
				if(r>=m) break;
				ls.pb(t.substr(i,c));
			}
		}
		sort(ALL(ls));
		int pos=lower_bound(ALL(ls),s)-ls.begin();
		if(pos==k) return t;
	}
	return "";
}

void main(){
	rep(m,n,15){
		auto t=sol(m);
		if(SIZ(t)){
			cout<<t<<'\n';
			return;
		}
	}
	cout<<"Impossible"<<'\n';
}
}

namespace SB{
constexpr int N=2000+5, INF32=1.01e9;
int f[N],frm[N];
void main(){
	fill(f,end(f),INF32);
	f[0]=0;
	rep(i,0,k){
		rep(x,1,k){
			int w=0;
			if(x<=n-1){
				w=x*x-x*(x-1)/2;
			}else{
				w=(n-1)*x-(n-1)*(n-2)/2;
			}
			// cout<<x<<' '<<w<<endl;
			if(i+w>k) continue;
			int t=f[i]+x+1;
			if(t<f[i+w]){
				f[i+w]=t;
				frm[i+w]=i;
			}
		}
	}
	if(f[k]==INF32){
	cout<<"Impossible"<<'\n';
	return;
	}
	for(int x=k; x; x=frm[x]){
		int y=frm[x];
		int c=f[x]-f[y];
		rep(i,1,c-1) cout<<0;
		cout<<1;
	}
	cout<<'\n';
}
}

signed main(){
	signed tid,cse; for(cin>>tid>>cse; cse--; clear())[&](){
		cin>>n>>k;
		cin>>s;

		if(n<=15)
			return bf::main();
		if(4<=tid && tid<=6)
			return SB::main();
	}();
}
