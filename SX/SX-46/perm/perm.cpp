#include "perm.h"
#include <bits/stdc++.h>
const int N = 3e4+10;

void init(int c, int t) {
    return;
}
int t[N];
std::vector<int> perm(int n) {
    //freopen("perm.in","r",stdin);
    //freopen("perm.out","w",stdout);
   // query(0, 3);
   std::vector<int> P(n);
   for(int i=0; i<=n; i++) t[i]=0;
    //query(3, 4);
  //  query(1, 5);
   // query(3, 5);
    int cnt=1;
    int Tap_0=0, lr=0;
    while(!t[0]){
        int en = query(0,n-1-cnt);
        t[en] = 1,P[n-cnt]=en;
        if(t[0]) {
            Tap_0 = n-cnt;lr=1;break;
        }//right full
        int be = query(0+cnt,n-1);
        t[be] = 1,P[cnt-1]=be;
        Tap_0 = cnt-1;
        cnt++;lr=0;//left full
    }
    int num=0, step=1;
    while(t[num])num++;
    if(lr==1){
        for(int i=Tap_0-step; !P[i]&&i<n; i--){
            int mid = query(i,n-1);
            if(mid<num) P[i] = num,t[num]=1;
            else P[i] = mid,t[mid]=1;
            while(t[num])num++;
        }
    }
    if(lr==0){
        for(int i=Tap_0+step; !P[i]&&i<n; i++){
            int mid = query(0,i);
            if(mid<num) P[i] = num,t[num]=1;
            else P[i] = mid,t[mid]=1;
            while(t[num])num++;
        }
    }
    return P;
}
