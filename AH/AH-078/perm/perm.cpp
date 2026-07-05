#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    vector<int> q;
    for(int i=2;i<=n;i++){
        int t=query(i,n);
        q.push_back(t);
        if(t==0){
            break;
        }
    }
    int a[30005],num=0;
    for(int i=1;i<=n;i++){
        int t=query(1,n-i);
        if(t==0){
            break;
        }
        a[i]=t;
        num++;
    }
    for(int i=num;i>=1;i--){
        q.push_back(a[i]);
    }
    return q;
}
