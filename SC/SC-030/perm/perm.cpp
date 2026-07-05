#include "perm.h"

#include<bits/stdc++.h>
#define il inline __attribute((always_inline))
//#define DBG

#ifdef DBG
#define dbg(...) fprintf(stderr,__VA_ARGS__)
#else
#define dbg(...) void()
#endif

using u32=unsigned int;
using i64=long long;
using u64=unsigned long long;

namespace ZIGAOOOOOO{
	
//	std::map<std::array<int,2>,int> mp;
	const int N=30010;
	int nn;
	int qryl[N],qryr[N];
	
	int qry(int l,int r){
		if(l==0&&r==nn-1) return nn;
		if(l==0){
			if(qryl[r]==-1) qryl[r]=query(l,r);
			return qryl[r];
		}else{
			if(qryr[l]==-1) qryr[l]=query(l,r);
			return qryr[l];
		}
	}
	
	std::vector<int> perm(int n) {
		memset(qryl,-1,sizeof(qryl));
		memset(qryr,-1,sizeof(qryr));
		nn=n;
		
		int l=0,r=n-1,i;
		
		l=n-2;
		while(l>=0&&qry(0,l)) --l;
		r=++l;
		
		int now=1,q;
		std::vector<int> res(n,-1);
		res[l]=0;
		
		std::set<int> st;
		for(i=0;i<n;++i) if(res[i]==-1) st.insert(i);
		
		
		while(now<n){
			if(qry(0,r)>now){
				while((q=qry(--l,n-1))<=now);
				auto it=st.lower_bound(l);
				q=std::min(qry(l,n-1),qry(0,r));
				while(now<q){
					res[*it]=now++;
					it=st.erase(it);
				}
			}else{
				while((q=qry(0,++r))<=now);
				auto it=st.upper_bound(r);
				q=std::min(qry(l,n-1),qry(0,r));
				while(now<q){
					--it;
					res[*it]=now++;
					it=st.erase(it);
				}
			}
		}
		
		return res;
	}
}

void init(int c, int t) {}
std::vector<int> perm(int n){return ZIGAOOOOOO::perm(n);}