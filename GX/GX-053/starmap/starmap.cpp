#include "starmap.h"
#include<iostream>
#include<algorithm>
#include<queue>
#include<array>
#include<map>
#include<set>
#define vec vector
#define pb push_back
#define arr array
#define SIZ(x) (x).size()
#define rep(i,l,r) for(int i=(l),i##_=(r); i<=i##_; i++)
#define per(i,l,r) for(int i=(l),i##_=(r); i>=i##_; i--)
using namespace std;

int tid;

void init(int c,int t){
	tid=c;
}

namespace bf{
int n;
int id[12][12];
int ans;
vec<arr<int,2>> ls;
vec<int> op,aop;
void dfs(int stp,int e,int lst){
	if(__builtin_popcount(e) > __builtin_popcount(ans)){
		ans=e;
		aop=op;
	}
	if(stp>8) return;
	rep(i,lst+1,SIZ(ls)-1){
		auto [s,c]=ls[i];
		op.pb(s);
		dfs(stp+1,e^c,i);
		op.pop_back();
	}
}
void main(int _n,int m,int k,int p,vec<int> u,vec<int> v){
	n=_n;
	int tot=0;
	rep(i,1,n){
		rep(j,i+1,n){
			id[i][j]=tot++;
		}
	}
	({auto _=move(ls);});
	rep(s,0,(1<<n)-1){
		if(__builtin_popcount(s) == k){
			int c=0;
			rep(i,1,n) if(s>>(i-1)&1){
				rep(j,i+1,n) if(s>>(j-1)&1){
					c^=1<<id[i][j];
				}
			}
			ls.pb({s,c});
		}
	}
	ans=0;
	({auto _=move(aop);});
	int e=0;
	rep(i,0,m-1){
		e^=1<<id[u[i]][v[i]];
	}
	dfs(1,e,-1);
	// cout<<"ans "<<ans<<endl;
	report(__builtin_popcount(ans));
	for(auto s:aop){
		vec<int> t;
		rep(i,1,n) if(s>>(i-1)&1){
			t.pb(i);
		}
		invert(t);
	}
}
}

void starmap(int n,int m,int k,int p,vec<int> u,vec<int> v){
	if(n<=8)
		return bf::main(n,m,k,p,u,v);
}