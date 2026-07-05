#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
std::vector<int> ans; 
int vis[N];
map<pair<int,int>,bool> mp1;
map<pair<int,int>,int>  mp2; 
int Query(int l,int r,int n) {
	pair<int,int> res=make_pair(l,r);
	if(mp1[res]) return mp2[res];
	else {
		mp1[res]=true;
		mp2[res]=query(l,r);
		return mp2[res];
	}
}
void init(int C,int T) {
	return ; 
} 
int find_0(int n) {
	int l=0,r=n-1,idx=0;
	int op=1;
	while(l<r) {
		int mid=(l+r)/2;
		if(op) {
			int res=Query(l,mid,n);
			if(res==0) idx=mid+1,l=mid+1;
			else       r=mid;
		}
		else {
			int res=Query(mid,r,n);
			if(res==0) idx=mid-1,r=mid-1;
			else       l=mid;
		}
		op^=1;
	}
	return idx;
}
int find_v(int L,int R,int val,int n) {
	int idx=-1,d=0,pw=1;
	if(Query(0,R,n)>=val+1) {	
		//do left
		int l=L,d=0,pw=1,op=1;
		while(true) {
			d+=pw*op;
			l=L-d;
			if(pw==0) break;
			if(l<0) {pw>>=1,op=-1; continue;}
			int res=Query(l,R,n);
			if(res>=val+1) idx=l,pw>>=1,op=-1;
			else           pw<<=1,op=1;
		}
		return idx;
	}
	else {
		// do right
		int r=L,d=0,pw=1,op=1;
		while(true) {
			d+=pw*op;
			r=R+d;
			if(pw==0) break;
			if(r>n-1) {pw>>=1,op=-1; continue;}
			int res=Query(L,r,n);
			if(res>=val+1) idx=r,pw>>=1,op=-1;
			else           pw<<=1,op=1;
		}
		return idx;
	}
}
struct node {int l,r,val;};
void clear(int n) {
	ans.clear(); ans.resize(n); 	
	for(int i=0;i<=n;i++) vis[i]=false;
	mp1.clear(); mp2.clear();
}
std::vector<int> perm(int n) {
	clear(n);
	int idx0=find_0(n);
	ans[idx0]=0; vis[0]=true;
	int L=idx0,R=idx0;
	int valL=0,valR=n-1;
	vector<node> vec;
	while(L!=0||R!=n-1) {
		int val=Query(L,R,n);
		int idx=find_v(L,R,val,n);
		ans[idx]=val; vis[val]=true;
		if(idx<=L) {
			val=Query(idx,R,n);
			vec.push_back((node){idx+1,L-1,val});
			L=idx;
		}
		else {
			val=Query(L,idx,n);
			vec.push_back((node){R+1,idx-1,val});
			R=idx;
		}
	}
	int val=0;
	for(node t:vec) {
		for(int i=t.l;i<=t.r;i++) {
			while(vis[val]) val++;
			ans[i]=val; vis[val]=true;
		}
	}
	return ans;
}
