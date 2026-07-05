#include<algorithm>
#include<stdio.h>
#include "starmap.h"
#define ll long long

using namespace std;

ll rd() {
	char c=getchar(); ll x=0, y=1;
	while(!(c >= '0' && c <= '9' || c == '-')) c=getchar();
	if(c == '-') y=-1, c=getchar();
	while(c >= '0' && c <= '9') x=x*10+c-'0';
	return x*y;
}

int C, T;
void init(int c, int t) {
    C=c, T=t;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    report(n*(n-1)/2);
}
