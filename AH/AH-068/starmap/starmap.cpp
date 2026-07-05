#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long 
#define N 10005
#define MOD 1e9+7
using namespace std;
void init(int c, int t) {
    return;
}
int fast_pow(int x,int y){
	if(y==0) return 1;
	int mid=fast_pow(x,y/2);
	mid=mid*mid%MOD;
	if(y%2==1) mid=mid*x%MOD;
	return mid;
}
int inv(int x){
	return fast_pow(x,MOD-2);
}
int C(int m,int n){
	return inv(m)/inv(n);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    report(n*(n-1)/2);
}
