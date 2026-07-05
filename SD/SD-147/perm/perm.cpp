#include<bits/stdc++.h>
#include "perm.h"
#define FOR(i,l,r) for(int i = l; i<=r; i++)
#define ROF(i,r,l) for(int i = r; i>=l; i--)
#define cmax(x,y) x=max(x,y)
#define cmin(x,y) x=min(x,y)
#define all(x) (x).begin(),(x).end()
using namespace std;
const int N = 3e4+10;
vector<int> ans;
set<int> st;
typedef pair<int,int> pii;
map<pii,int> mp;
int nn;
int qry(int l,int r){
	if(mp.count({l,r}))return mp[{l,r}];
	return mp[{l,r}]=query(l,r);
}
int getr(int L, int lb, int x){
	int mid,ans=0,l=lb,r=nn-1;
	while(l<=r){
		mid = l+r>>1;
		if(qry(L,mid)>x)ans=mid,r=mid-1;
		else l=mid+1;
	}
	return ans;
}
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
	nn=n;
	ans.resize(n,0);
	st.clear();
	FOR(i,0,n-1)st.insert(i);
	mp.clear();
	
	int L,R;
	if(qry(0,0)==1)L=R=0;
	else L=R=getr(0,0,0);
	ans[L]=0;
	st.erase(L);
	int mex=1;
	while(mex<n){
		bool fg;
		if(mp.count({0,R}))fg=mp[{0,R}]==mex; 
		else if(mp.count({L,n-1}))fg=mp[{L,n-1}]>mex;
		else fg=qry(0,R)==mex;
		if(fg){
			int ptr = R;
			if(qry(L,R+1)>mex)ptr=R+1;
			else{
				while(1){
					ptr=min(n-1,ptr+2);
					if(qry(L,ptr)>mex){
						if(qry(L,ptr-1)>mex)ptr--;
						break;
					}
				}
			}
			ans[ptr]=mex;
			st.erase(ptr);
			R=ptr;
		}else{
			int ptr = L;
			if(qry(L-1,R)>mex)ptr=L-1;
			else{
				while(1){
					ptr=max(0,ptr-2);
					if(qry(ptr,R)>mex){
						if(qry(ptr+1,R)>mex)ptr++;
						break;
					}
				}
			}
			ans[ptr]=mex;
			st.erase(ptr);
			L=ptr;
		}
		int tmp=mex;
		mex=qry(L,R);
		FOR(j,tmp+1,mex-1){
			auto it = st.upper_bound(L);
			ans[*it] = j;
			st.erase(it);
		}
	}
	return ans;
}

