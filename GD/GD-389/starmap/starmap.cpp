#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	int x=m;
	while (x+k*(k-1)/2<=n*(n-1)/2){
		x+=k*(k-1)/2;
	}
    report(x);
}
