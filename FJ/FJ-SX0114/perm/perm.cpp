#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n){
    int mm,num,m91;
    vector<int> q(n);
        for(int i=0;i<=n-1;i++){
            num=query(i,i);
            if(num!=0){
                mm=i;
                q[i]=0;
                break;
            }
        }
        bool nm=false;
        for(int i=0;i<=mm-1;i++){
            num=query(i,mm);
            if(num!=1){
                q[i]=1;
                nm=true;
                m91=i;
                break;
            }
        }
        if(nm==false){
            for(int i=mm+1;i<=n-1;i++){
                num=query(mm,i);
                if(num!=1){
                q[i]=1;
                nm=true;
                m91=i;
                break;
            }
            }
        }
        num=2;
    for(int i=0;i<=n-1;i++){
        if(i!=m91&&i!=mm){
            q[i]=num;
            num++;
        }
    }
    return q;
}
