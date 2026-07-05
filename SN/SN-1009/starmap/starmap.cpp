#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

#define mem(a, x) memset(a, x, sizeof(a))
#define rep(i,a,x) for(int i=a;i<=x;i++)
#define dep(i,a,x) for(int i=a;i>=x;i--)
template<typename T> MAX(T&a,T b){if(a<b) a=b;}
template<typename T> MIN(T&a,T b){if(a>b) a=b;}
void pr() {cout<<endl;}
template<typename T, typename... Ts> pr(T a, Ts... b) {cout<<a<<" "; pr(b...); }
int id;

void init(int c, int t) {
    return;
}

int a[510][510];

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
//    report(6);
//    invert(std::vector<int>{1, 3});
//    invert(std::vector<int>{1, 4});
//    invert(std::vector<int>{2, 4});
//    invert(std::vector<int>{3, 4});
	mem(a, 0);
	int ans1 = n*(n-1)/2;
	if((ans1-m)&1) ans1--;
	report(ans1);
	rep(i,0,m-1)
	{
		a[u[i]][v[i]] = 1;
	}
	rep(i,1,n-1)
	{
		rep(j,i+1,n)
		{
//			if()
		}
	}
}
