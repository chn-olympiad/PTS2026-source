#include "perm.h"
#include<set>
using namespace std;
const int N=3e4+7;
void init(int c, int t) {
    return;
}
int query(int l,int r);
int L,R;
set<int> S; 
void find0(int n,vector<int> &res){
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)/2,x;
		x=query(l,mid);
		if(x!=0) r=mid;
		else l=mid+1;
	}
	L=R=l;
	res[l]=0;
	S.erase(l);
} 
void find(int n,int num,vector<int> &res){
	if(query(L,R)>num){
		int ip=*S.upper_bound(L);
//		printf(" %d %d\n",ip,num);
		res[ip]=num;
		S.erase(ip);
	}
	else if(R<n-1&&query(L,n-1)>num){
		int l=R+1,r=n-1;
		while(l<r){
			int mid=(l+r)/2,x;
			x=query(L,mid);
			if(x>num) r=mid;
			else l=mid+1;
		}
		res[l]=num;
//		printf(" %d %d\n",l,num);
		S.erase(l);
		R=l;
	} 
	else if(L>0&&query(0,R)>num){
		int l=0,r=L-1;
		while(l<r){
			int mid=(l+r+1)/2,x;
			x=query(mid,R);
			if(x>num) l=mid;
			else r=mid-1;
		}
		res[l]=num;
//		printf(" %d %d\n",l,num);
		S.erase(l);
		L=l;
	}
}

std::vector<int> perm(int n) {
	vector<int> ans;
	for(int i=0;i<n;i++) ans.push_back(-1);
	S.clear();
	for(int i=0;i<n;i++) S.insert(i); 
	find0(n,ans);
	for(int i=1;i<n;i++) find(n,i,ans);
    return ans;
}
/*
0 1
6
4 2 3 5 0 1
*/
/*
0 1
6
1 2 3 0 5 4
*/
/*

*/
//grader.cpp  -o perm -std=gnu++14 -O2 -static
