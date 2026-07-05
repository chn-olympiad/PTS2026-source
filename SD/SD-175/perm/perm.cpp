#include "perm.h"
#include <iostream>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <cstring>
#include <cstdlib>
#include <bitset>
#include <stack>
#include <queue>
#include <vector>
#include <array>
void init(int c, int t) {
    return ;
}
std::vector<int> perm(int n) {
	std::vector<int>a(n+3);
	std::vector<int>exi(n+3);
	for(int i=0;i<=n;i++)a[i]=-1,exi[i]=0;
	int l=0,r=n-1;
	int cnt=n-1;
	int x=-1,y=-1;
	while(l<r){
		x=(x==-1?query(l+1,r):x),y=(y==-1?query(l,r-1):y); 
		if(x>y){
			if(!exi[x]){a[l]=x;exi[x]=1;}
			else {
				while(exi[cnt])cnt--;
				exi[cnt]=1;a[l]=cnt;
			}
			l++;x=-1;
		}
		else {
			if(!exi[y]){a[r]=y;exi[y]=1;}
			else {
				while(exi[cnt])cnt--;
				exi[cnt]=1;a[r]=cnt;
			}
			r--;y=-1;
		}
	}
	a[l]=0;
	std::vector<int>ans;
	for(int i=0;i<n;i++)ans.emplace_back(a[i]);
	return ans;
}

/*

If I walk, would you run?
If I stop, would you come?
If I say you're the one, would you believe me?

*/































