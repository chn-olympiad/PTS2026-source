//TeamA$2026SX_Day2*AC~
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t){return;}
vector<int> perm(int n){
    vector<int>p(n,-1),pos;
    int l=1,r=n-1,tmp=n,lst=n,pos0,x,k;
    for(;;l++){
        tmp=query(l,r);
        if(lst-tmp){
            p[l-1]=tmp;
            lst=tmp;
        }
        if(tmp==0){
            pos0=l-1;
            l=0;
            break;
        }
        if(l==r){
            p[l]=0;
            pos0=r;
            l=0;
            break;
        }
    }
    lst=n;
    r--;
    for(;;r--){
        tmp=query(l,r);
        if(lst-tmp){
            p[r+1]=tmp;
            lst=tmp;
        }
        if(r==pos0)break;
    }
    set<int>st,m;
    for(int i=0;i<n;i++){
        x=p.at(i);
        if(x+1){
            pos.push_back(i);
            st.insert(x);
        }
    }
    for(int i=0;i<n;i++){
        if(!st.count(i)){
            m.insert(i);
        }
    }
    l=r=pos[0];
    k=0;
    for(int i=0;i<n;i++){
        if(p[i]==-1){
            if(i>r){
                l=r;
                r=pos[++k];
            }
            auto f=m.lower_bound(max(p[l],p[r]));
            p[i]=*f;
            m.erase(f);
        }
    }
    return p;
}