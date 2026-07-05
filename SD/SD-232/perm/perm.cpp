#include"perm.h"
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
#define pb emplace_back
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
const int maxn=3e4+5,inf=0x3f3f3f3f,Inf=0x7fffffff;
const i64 llinf=0x3f3f3f3f3f3f3f3f;
int ID,QWQ;
void init(int _ID,int _T){ID=_ID,QWQ=_T;}
queue<int>q;
int pos[maxn];
int ask[maxn];
vector<int> perm(int n){
	while(!q.empty())q.pop();
	vector<int>a(n);
	rep(i,0,n-1)pos[i]=ask[i]=-1;
	int p=n-1,z;
	ask[n]=n;
	while(p&&(ask[p]=query(0,p-1))>0){
		if(ask[p]<ask[p+1])pos[ask[p]]=p;
		--p;
	}
	z=p,p=0;
	while(p<z){
		ask[p]=query(p+1,n-1);
		if(!p||ask[p]<ask[p-1])pos[ask[p]]=p;
		++p;
	}
	a[z]=0;
	int l=z,r=z;
	for(p=1;p<n;++p){
		if(pos[p]==-1){assert(!q.empty()),a[q.front()]=p,q.pop();continue;}
		a[pos[p]]=p;
		if(pos[p]>r){
			rep(i,r+1,pos[p]-1)q.push(i);
			r=pos[p];
		}else{
			rep(i,pos[p]+1,l-1)q.push(i);
			l=pos[p];
		}
	}
	return a;
}
/*
g++ perm.cpp grader.cpp -o a -std=c++14 -O2 -Wall -Wextra -Wshadow -Wl,--stack=1073741824
*/

