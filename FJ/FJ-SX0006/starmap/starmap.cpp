#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t){return ;}

int cnt[505];
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v){
    memset(cnt,0,sizeof(cnt));
    for (int x:u) cnt[x]++; for (int x:v) cnt[x]++;
    // for (int i=1;i<=n;i++) printf("%d ",cnt[i]); puts(">>>>>>>");
    int res=n*(n-1)/2, c1=0;
    int D=k*(k-1)/2;
    if (k&1){
        for (int i=1;i<=n;i++)
            if (n-1-cnt[i]&1) c1++;
        res-=c1/2;
        if (D%2==0){
            if ((res-m)&1){
                if (!c1) res-=3;
                else res--;
            }
        }
    }else{
        if (D%2==0){
            if (res-m&1) res--;
        }
    }
    report(max(res,m));
    return ;
}