#include "perm.h"



void init(int c, int t) {

    return;
}
std::vector<int> perm(int n) {
    int book[n];
    std::vector<int> ans(n);
    for(int i=0;i<n;i++){
        ans[i]=-1;
        book[i]=-1;
    }
    book[0]=book[1]=1;
    ans[0]=0;
    int kk=1;
    int k=0;
    for(int i=1;i<n;i++){
        k=query(0,i);
        if(kk!=k){
            ans[i]=kk;
            book[kk]=1;
            kk=k;
        }
    }
    int cnt=2;
    for(int i=1;i<n;i++){
        if(ans[i]==-1){
            if(book[cnt]==1){
                while(book[cnt]==1){
                    cnt++;
                }
            }
            ans[i]=cnt;
            book[cnt]=1;
        }
    }
    std::vector<int> x(n);
    for(int i=0;i<n;i++){
        x[i]=ans[i];
    }

    return x;
}
