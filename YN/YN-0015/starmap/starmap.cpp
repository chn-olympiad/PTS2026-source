// author@fkxr(lg uid=995934)
// [0,2]
#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    if(k*(k-1)/2%2==1)report(n*(n-1)/2);
    else {
        int res=n*(n-1)/2;
        if(res%2!=m%2)--res;
        report(res);
    }
    // 人力所不能
}
