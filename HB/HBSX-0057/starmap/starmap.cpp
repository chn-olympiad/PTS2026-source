#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int cflag,tflag;
void init(int c, int t) {cflag=c;tflag=t;}

int l,a,b;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	l=n*(n-1)/2;a=l-m;b=a/((k-1)*k/2);b=min(b,p);report(l-(a-b*((k-1)*k/2)));
}