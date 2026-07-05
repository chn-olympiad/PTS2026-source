#include"starmap.h"
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
#define PY puts("Yes")
#define PN puts("No")
#define PW puts("-1")
#define P0 puts("0")
#define PU puts("--------------------")
#define P__ puts("")
#define deb(val) cerr<<#val<<'='<<val<<' '
#define debl(val) cerr<<#val<<'='<<val<<'\n'
#define rep(a,b,c) for(int a=(b);a<=(c);++a)
#define per(a,b,c) for(int a=(b);a>=(c);--a)
#define reprange(a,b,c,d) for(int a=(b);a<=(c);a+=(d))
#define perrange(a,b,c,d) for(int a=(b);a>=(c);a-=(d))
#define graph(i,j,k,l) for(int i=k[j];i;i=l[i].nxt)
#define mp make_pair
#define fi first
#define se second
#define pc putchar
#define il inline
#define pb push_back
#define eb emplace_back
#define lowb lower_bound
#define uppb upper_bound
#define popc __builtin_popcountll
#define un using namespace
#define all(x) x.begin(),x.end()
#define mem(x,y) mem(x,y,sizeof x)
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
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}return x*f;
}
template<typename T>inline void write(T x,char ch='\n'){
	if(x<0)x=-x,putchar('-');
	int y=0;static char z[40];
	while(x||!y)z[y++]=x%10+48,x/=10;
	while(y--)putchar(z[y]);if(ch)putchar(ch);
}
bool Mbg;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
const int mod=998244353;
template<typename T1,typename T2>inline void adder(T1 &x,T2 y){x+=y,(x>=mod)&&(x-=mod);}
template<typename T1,typename T2>inline void suber(T1 &x,T2 y){x-=y,(x<0)&&(x+=mod);}
const int maxn=505,inf=0x3f3f3f3f,Inf=0x7fffffff;
const i64 llinf=0x3f3f3f3f3f3f3f3f;
int ID,QWQ;
int n,k;
void init(int _ID,int _T){ID=_ID,QWQ=_T;}
vector<int>G[maxn];
namespace sub2{
	int vis[maxn][maxn];
	vector<vector<int>>opt;
	vector<int> mv(int x,int y,int z){
		vector<int>arr(3);
		arr[0]=x,arr[1]=y,arr[2]=z,vis[x][y]^=1,vis[x][z]^=1,vis[y][z]^=1;
		return arr;
	}
	void main(){
		rep(i,1,n)rep(j,1,n)vis[i][j]=0;
		opt.clear();
		rep(i,1,n)for(int j:G[i])vis[i][j]=1;
		rep(i,1,n){
			vector<int>vec;
			rep(j,i+1,n)if(!vis[i][j])vec.pb(j);
			reprange(_,1,(int)vec.size()-1,2){
				int x=vec[_-1],y=vec[_];
				opt.eb(mv(i,x,y));
			}
		}
		rep(i,1,n)rep(j,i+1,n)rep(k,j+1,n)if(vis[i][j]+vis[i][k]+vis[j][k]<=1)opt.eb(mv(i,j,k));
		int ans=0;
		rep(i,1,n)rep(j,i+1,n)ans+=vis[i][j];
		report(ans);
		for(auto i:opt)invert(i);
	}
}
void starmap(int _n,int m,int _k,int P,vector<int>eu,vector<int>ev){
	n=_n,k=_k;
	rep(i,1,n)G[i].clear();
	rep(i,0,m-1)G[min(eu[i],ev[i])].eb(max(eu[i],ev[i]));
	if(k==3)return sub2::main();
	report(n*(n-1)/2);
}
/*
g++ starmap.cpp grader.cpp -o a -std=c++14 -O2 -static -Wl,--stack=1073741824
*/

