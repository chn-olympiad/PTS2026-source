#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

int sl[30009];
bool tru[30009];

void init(int c,int t){
    return;
}

std::vector<int> perm(int n){

    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);

    int l1=0,r1=n-1;
    while(l1<r1){
        int mid=(l1+r1)/2;
        int w=query(l1,mid);
        if(w==0){
            l1=mid+1;
        }else{
            r1=mid;
        }
    }

    tru[0]=true;
    int sqe=1;
    for(int i=l1+1;i<n;i++){
        int w=query(l1,i);
        if(w!=sqe){
            tru[sqe]=true;
            sl[i]=sqe;
            sqe=w;
        }
    }

    for(int i=l1-1;i>=0;i--){
        int w=query(i,n-1);
        if(w!=sqe){
            tru[sqe]=true;
            sl[i]=sqe;
            sqe=w;
        }
    }

    int j=0;
    while(tru[j]){
        j++;
    }

    for(int i=0;i<n;i++){
        if(sl[i]==0&&i!=l1){
            sl[i]=j;
            tru[j]=true;
            j++;
            while(tru[j]){
                j++;
            }
        }
    }

    return std::vector<int>(sl,sl+n-1);
}
