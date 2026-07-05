//tyk
#include "perm.h"
void init(int c, int t){
    return ;
}
std::vector<int> perm(int n){
    std::vector<int>a;
    int maxx=query(0, n-1),tmp=1;
    for(int i=0;i<=n-1;i++){
        int tmp=query(i,i);
        if(tmp==1)
            a.push_back(0);
        else if(tmp<maxx){
            a.push_back(tmp);
            tmp++;
        }
        else
            a.push_back(maxx+1);
    }
    return a;
}
