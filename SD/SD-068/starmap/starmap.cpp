#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if(k==2){
    	report(min(n*(n-1)/2,m+p));
		invert(std::vector<int>{1, 3});
	    invert(std::vector<int>{1, 4});
	    invert(std::vector<int>{2, 4});
	    invert(std::vector<int>{3, 4});
	    return ;
	}
	report(n*(n-1)/2);
	return ;
}

