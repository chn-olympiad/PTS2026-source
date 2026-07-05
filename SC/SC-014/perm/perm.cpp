#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int n,d,flg[1000010];
vector<int>a;
std::vector<int> perm(int n) {
    d=n-1;
    a.resize(n);
    for(int i=0;i<=n;i++)flg[i]=0;
    int tl=0,tr=n-1,now=n,px=query(0,n-2),py=query(1,n-1);
    while(tl<tr){
        if(px>py){
            if(px==now){
                while(flg[d])d--;
                a[tr]=d,flg[d]=1;
            }else
                a[tr]=px,flg[px]=1;
            tr--;
            now=px;
            if(tl<tr)
                px=query(tl,tr-1);
        }else{
            if(py==now){
                while(flg[d])d--;
                a[tl]=d,flg[d]=1;
            }else
                a[tl]=py,flg[py]=1;
            tl++;
            now=py;
            if(tl<tr)
                py=query(tl+1,tr);
        }
    }
    a[tl]=0;
    return a;
}