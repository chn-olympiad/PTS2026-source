#include<bits/stdc++.h>
#include "starmap.h"
void init(int c, int t);
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	long long person = n * (n - 1) / 2, f = k * (k - 1) / 2;
	report((person - m) / f * f + m);
}