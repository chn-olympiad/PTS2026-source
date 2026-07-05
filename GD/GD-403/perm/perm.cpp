#include "perm.h"
#include<bits/stdc++.h>
#define pr std::pair<int,int>
#define fi first
#define se second
#define endl '\n'
const int N=30005;
namespace qwertyuiop{
	int c,t,a[N],p[N];
	std::map<pr,int>vis;
	void init(int c, int t) {
		qwertyuiop::c=c;
		qwertyuiop::t=t;
	    return;
	}
	int query_(int l,int r){
		if(vis.count(pr(l,r)))return vis[pr(l,r)];
		return vis[pr(l,r)]=query(l,r);
	}
	int erfenL(int l,int r,int L,int k){
		if(l==r)return l;
		int mid=l+r>>1;
		int z=query_(L,mid);
		if(z>k)return erfenL(l,mid,L,k);
		return erfenL(mid+1,r,L,k);
	}
	int erfenR(int l,int r,int R,int k){
		if(l==r)return l;
		int mid=l+r+1>>1;
		int z=query_(mid,R);
		if(z>k)return erfenR(mid,r,R,k);
		return erfenR(l,mid-1,R,k);
	}
	std::vector<int> perm(int n) {
		vis.clear();
		p[0]=erfenL(0,n-1,0,0);
		a[p[0]]=0;
		int l=p[0],r=p[0];
		std::set<int>st;
		for(int i=0;i<n;i++){
			if(i!=p[0])st.insert(i);
		}
		std::vector<int>v;
		for(int i=1;i<n;i++){
			if(l<r&&query_(l,r)>i){
				int pos=*st.lower_bound(l);
				p[i]=pos;
			}else{
				if(l>0&&query_(0,r)>i){
					p[i]=erfenR(0,l,r,i);
				}else{
					p[i]=erfenL(r,n-1,l,i);
				}
			}
			l=std::min(l,p[i]);
			r=std::max(r,p[i]);
			a[p[i]]=i;
			st.erase(p[i]);
		}
		for(int i=0;i<n;i++)v.push_back(a[i]);
	    return v;
	}
}
void init(int c, int t) {
	qwertyuiop::init(c,t);
}
std::vector<int> perm(int n) {
	return qwertyuiop::perm(n);
}
