#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
int C;
void init(int c,int t){
	C=c;
	return;
}
vector<int> perm(int n){
	vector<int> res(n,0),rs(n,0),usd(n,0);
	int l=0;
	int r=n-1,nw=n-1;
	res[l]=query(l+1,r),rs[l]=res[l],usd[res[l]]=1;while(usd[nw])--nw;
	res[r]=query(l,r-1),rs[r]=res[r],usd[res[r]]=1;while(usd[nw])--nw;
	while(l+1<=r-1){
		if(res[l]<res[r]){
			--r;
			int v=query(l,r-1);
			rs[r]=v;
			if(usd[v])v=nw;
			res[r]=v,usd[res[r]]=1;
			while(usd[nw])--nw;
		}
		else{
			++l;
			int v=query(l+1,r);
			rs[l]=v;
			if(usd[v])v=nw;
			res[l]=v,usd[res[l]]=1;
			while(usd[nw])--nw;
		}
	}
	return res;
}
/*
function Cpl(){ g++ grader.cpp $1.cpp -o $1 -std=c++14 -Wall -Wextra -Wconversion $2; }
function Car(){ Cpl $1 $2 && size -G $1 && time ./$1; }
function Tst(){ cp $1$2.in $1.in && cp $1$2.ans $1.ans && Car $1 $3 && cp $1.out $1$2.out && diff -w $1.ans $1.out; }
function Csd(){ Cpl $1 -Wshadow; }
function Tub(){ Tst $1 $2 -fsanitize=address,undefined; }
function To2(){ Tst $1 $2 -O2; }
function Tal(){ Csd $1 && Tub $1 $2 && To2 $1 $2; }
*/
