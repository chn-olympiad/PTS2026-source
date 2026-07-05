#include <bits/stdc++.h>
#include "starmap.h"

namespace shw{
	using namespace std;
	const int MAXN=510;
	int C,T;
	vector<int> G[MAXN];
	void init(int c,int t){
		C=c,T=t;
	    return;
	}
	void starmap(int n, int m, int k, int p, std::vector<int> u,
	    std::vector<int> v) {
	    report(n*(n-1)/2);
	}
}

void init(int c, int t) {
    shw::init(c,t);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    shw::starmap(n,m,k,p,u,v);
}
