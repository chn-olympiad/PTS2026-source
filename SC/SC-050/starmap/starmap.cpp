#include "starmap.h"
#include<bits/stdc++.h>
#define pb push_back
#define eb emplace_back
#define pii pair<int,int>
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define Rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;

void init(int c, int t) {
	return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	report(n*(n-1)/2);
	rep(i,1,p) {
		vector<int> res;
		if (i&1) {
			rep(j,1,k) res.eb(j);
		} else {
			rep(j,n-k+1,n) res.eb(j);
		}
		invert(res);
	}
	return ;
}