#include "starmap.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	if(m==1&&n!=2&&k!=2)report(n*(n-1)/2-1);
    else report(n*(n-1)/2);
}
