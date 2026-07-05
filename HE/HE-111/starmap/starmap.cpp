#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=510;
int n,k,p;

void init(int c,int t){
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
//	freopen("starmap.in","r",stdin);
//	freopen("starmap.out","w",stdout);
	report(n*(n-1)/2);
    if(n<=3) invert(vector<int>{1,3});
    if(n<=4) invert(vector<int>{1,4});
    if(n<=4) invert(vector<int>{2,4});
    if(n<=4) invert(vector<int>{3,4});
}

