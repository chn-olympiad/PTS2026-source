#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
#define IOS ios::sync_with_stdio(false)
#define PY puts("Yes")
#define PN puts("No")
#define PW puts("-1")
#define P0 puts("0")
#define P__ puts("")
#define PU puts("--------------------")
#define rep(a,b,c) for(int a=(b);a<=(c);++a)
#define per(a,b,c) for(int a=(b);a>=(c);--a)
#define reprange(a,b,c,d) for(int a=(b);a<=(c);a+=(d))
#define perrange(a,b,c,d) for(int a=(b);a>=(c);a-=(d))
#define graph(i,j,k,l) for(int i=k[j];i;i=l[i].nxt)
#define deb(val) cerr<<#val<<'='<<val<<' '
#define debl(val) cerr<<#val<<'='<<val<<'\n'
#define mp make_pair
#define fi first
#define se second
#define pb emplace_back
#define il inline
#define pc putchar
#define un using namespace
#define popc __builtin_popcountll
#define mem(x,y) memset(x,y,sizeof x)
#define all(x) x.begin(),x.end()
#define lowb lower_bound
#define uppb upper_bound
#define lson(p) ((p)<<1)
#define rson(p) ((p)<<1|1)
#define lowbit(p) ((p)&-(p))
//#define double long double
//#define int long long
//#define int __int128
using namespace std;
using namespace __gnu_pbds;
using pii=pair<int,int>;
using i64=long long;
using u64=unsigned long long;
using i128=__int128;
template<typename T1,typename T2>inline bool ckmx(T1 &x,T2 y){return x>=y?0:(x=y,1);}
template<typename T1,typename T2>inline bool ckmn(T1 &x,T2 y){return x<=y?0:(x=y,1);}
inline auto rd(){
	int _x=0,_f=1;char _ch=getchar();
	while(_ch<'0'||_ch>'9'){if(_ch=='-')_f=-1;_ch=getchar();}
	while(_ch>='0'&&_ch<='9'){_x=(_x<<1)+(_x<<3)+(_ch^48);_ch=getchar();}return _x*_f;
}
template<typename T>inline void write(T _x,char _ch='\n'){
	if(_x<0)putchar('-'),_x=-_x;
	int _y=0;static char _z[40];
	while(_x||!_y)_z[_y++]=_x%10+48,_x/=10;
	while(_y--)putchar(_z[_y]);if(_ch)putchar(_ch);
}
bool Mbg;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
const int mod=998244353;
template<typename T1,typename T2>inline void adder(T1 &x,T2 y){x+=y,(x>=mod)&&(x-=mod);}
template<typename T1,typename T2>inline void suber(T1 &x,T2 y){x-=y,(x<0)&&(x+=mod);}
const int maxn=255,inf=0x3f3f3f3f,Inf=0x7fffffff;
const i64 llinf=0x3f3f3f3f3f3f3f3f;
int ID;
int n,m,a[maxn],b[maxn];
namespace sub1{
	int c[maxn][maxn];
	bool ok;
	vector<int>vec;
	void dfs(int rem){
		if(rem==m){
			bool valid=1;
			rep(i,1,m)if(c[rem][i]!=b[i])valid=0;
			if(valid){
				ok=1;
				PY;
				for(int i:vec)write(i,32);
				P__;
			}
			return;
		}
		if(ok)return;
		int num=c[rem][1]^c[rem][2];
		vec.pb(1);
		rep(i,1,rem-2)c[rem-1][i]=c[rem][i+2];
		c[rem-1][rem-1]=num;
		dfs(rem-1);
		vec.pop_back();
		
		if(ok)return;
		num=c[rem][rem-1]^c[rem][rem];
		vec.pb(2);
		rep(i,1,rem-2)c[rem-1][i+1]=c[rem][i];
		c[rem-1][1]=num;	
		dfs(rem-1);
		vec.pop_back();
	}
	void main(){
		rep(i,1,n)c[n][i]=a[i];
		ok=0;
		dfs(n);
		if(!ok)PN;
	}
}
namespace sub2{
	void main(){
		int sum=0;
		rep(i,1,n)sum^=a[i];
		if(sum!=b[1])return (void)PN;
		PY;
		rep(i,1,n-1)write(1,32);P__;
	}
}
namespace sub0{
	void main(){
		int sum=0;
		rep(i,1,n)sum^=a[i];
		rep(i,1,m)sum^=b[i];
		if(sum)return (void)PN;
		PY;
		rep(i,1,n-m)write(1,32);P__;
	}
}
inline void solve_the_problem(){
	n=rd(),m=rd();
	rep(i,1,n)a[i]=rd();
	rep(i,1,m)b[i]=rd();
	if(ID<=2)return sub1::main();
	if(ID==3)return sub2::main();
	return sub0::main();
}
bool Med;
signed main(){
	freopen("night.in","r",stdin);freopen("night.out","w",stdout);
//	freopen("night4.in","r",stdin);freopen("out.out","w",stdout);
	fprintf(stderr,"%.3lfMB\n",(&Mbg-&Med)/1048576.0);
	ID=rd();int _=rd();
	rep(__,1,_)solve_the_problem();
}
/*

*/

