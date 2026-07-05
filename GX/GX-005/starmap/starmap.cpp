#include "starmap.h"
#include<bits/stdc++.h>

using namespace std;

void init(int c, int t) {
    return;
}

int caculate(int n,int m){
    int up=1;
    int down=1;
    for(int i=0;i<m;i++){
        up *= n;
        n--;

        down*=(i+1);
    }
    return up/down;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int num = caculate(n,2);
    report(num);
}
