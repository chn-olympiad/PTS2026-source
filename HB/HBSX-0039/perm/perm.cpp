#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
	return;
}
vector<int>ans;
const int N=15;
void solve1(int n){
	for(int p=0,val=0;p<n;p++)
		for(int i=0;i+p<n;i++)
			if(query(i,i+p)==p+1)
				for(int k=i;k<=i+p;k++)
					if(ans[k]==-1)
						ans[k]=val++;
	return;
}
vector<int> perm(int n) {
	ans.resize(n,-1);
	if(n<=10)
		solve1(n);
	return ans;
}
