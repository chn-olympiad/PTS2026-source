#include "perm.h"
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
void init(int c, int t) {
    return;
}
unordered_map<ll,int> mp;
int N;
inline int ask(int l,int r){
	ll key=1ll*l*N+r;
	if(mp.find(key)!=mp.end()) return mp[key];
	return mp[key]=query(l,r);
}
set<int> st,stv;
vector<int> p;
inline bool ins_L(int l,int x){
	int i=*st.lower_bound(l);
	if(i>=N) return 0;
	return p[i]=x,st.erase(i),stv.erase(x),1;
}
inline bool ins_R(int r,int x){
	int i=*prev(st.upper_bound(r));
	if(i<0) return 0;
	return p[i]=x,st.erase(i),stv.erase(x),1;
}
std::vector<int> perm(int n) {
	N=n;
	mp.clear(),st.clear(),stv.clear();
	st.insert(-1);
	for(int i=0;i<n;++i) st.insert(i),stv.insert(i);
	st.insert(n);
	p=vector<int>(n,-1);
	int lst=n,st=0;
	vector<array<int,3>> vec;
	for(int i=n-1;i;--i){
		if(ask(0,i-1)!=lst){
			p[i]=ask(0,i-1),ins_L(i,p[i]);
			vec.pb({lst+1,i+1,0});
			lst=p[i];
			if(!lst){st=i;break;}
		}
	}
	lst=n;
	for(int i=0;i<st;++i){
		if(ask(i+1,n-1)!=lst){
			p[i]=ask(i+1,n-1),ins_R(i,p[i]);
			vec.pb({lst+1,i-1,1});
			lst=p[i];
		}
	}
	vec.pb({lst+1,st-1,1});
	sort(all(vec),greater<>());
	for(auto v:vec){
		int x=v[0],p=v[1],op=v[2];
		if(!op){
			while(SZ(stv)&&ins_L(p,*stv.rbegin()));
		}else{
			while(SZ(stv)&&ins_R(p,*stv.rbegin()));
		}
	}
	return p;
}
