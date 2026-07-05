#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

void init(int c, int t) {
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	int e=n*(n-1)/2,f=k*(k-1)/2;
	report(e-min((e-m)%f,(e-m)%f));
}

