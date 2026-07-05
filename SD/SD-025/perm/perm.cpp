#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
bool flag=0;
void init(int c,int t){
	if(9<=c&&c<=10)
		flag=1;
}
int get_pos(int n){
	if(flag)
		return 0;
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)>>1;
		if(query(0,mid))
			r=mid;
		else
			l=mid+1;
	}
	return l;
}
vector<int> perm(int n){
	vector<int>pos,p(n);
	int x=get_pos(n);
	int l=x,r=x,lval=query(l,n-1),rval=query(0,x);
	for(int i=1;i<n;i++){
		while(lval<=i){
			l--;
			lval=query(l,n-1);
			pos.push_back(l);
		}
		while(rval<=i){
			r++;
			rval=query(0,r);
			pos.push_back(r);
		}
		p[pos.back()]=i;
		pos.pop_back();
	}
	return p;
}
//int main(){
//	
//	return 0;
//}
