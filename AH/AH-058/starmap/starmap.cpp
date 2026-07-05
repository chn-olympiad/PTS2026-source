#include "starmap.h"
#include<bitset>
#include<queue>
#include<map>
#include<iostream>
using namespace std;
void init(int c, int t) {
    return;
}
int cnt[100040];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i=1;i<=n;i++)cnt[i]=0;
    for(int i=0;i<m;i++){
        cnt[u[i]]++;
        cnt[v[i]]++;
    }
    int sum=0;
    for(int i=1;i<=n;i++){
        if(cnt[i]%2==n%2){
            cnt[i]=n-2;
        }else{
            cnt[i]=n-1;
        }
        sum+=cnt[i];
    }
    report(sum/2);
    return ;
}
