#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
int a[N];
bitset<N>use;
void init(int c, int t){return;}
std::vector<int> perm(int n){
	use.reset();
	fill(a,a+n,0);
	int l=0,r=n-1,pos=n-1;
	a[0]=query(1,n-1);
	a[n-1]=query(0,n-2);
	use[a[0]]=use[a[n-1]]=1;
	while(pos>=0&&use[pos])--pos;
	while(pos>=0){
	  if(a[l]>a[r]){
		++l;
		a[l]=query(l+1,r);
		if(use[a[l]])a[l]=pos;
		use[a[l]]=1;
	  }
	  else{
		--r;
		a[r]=query(l,r-1);
		if(use[a[r]])a[r]=pos;
		use[a[r]]=1;
	  }
	  while(pos>=0&&use[pos])--pos;
	}
	vector<int>v(n);
	for(int i=0;i<n;++i)v[i]=a[i];
	return v;
}
/*
-std=gnu++14 -O2 -static

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

0 1
6
4 2 3 5 0 1

考虑我们只需要让所有包含 0 的区间 mex 是对的

我们考虑从边上往里面删

初始尝试把两边分别删掉，然后把两边较大的那个数删掉

如果一个数删掉之后 mex 不变，说明已经有比它小的数被删掉了，那么我们直接把当前最大的，还没放的值弄进来即可
*/