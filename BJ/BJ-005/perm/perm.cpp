#include "perm.h"
#include <vector>
const int MAXN = 30005;
int rval[MAXN],llim[MAXN],rlim[MAXN];
bool vis[MAXN];
void init(int c,int t){
}
std::vector <int> perm(int n){
    std::vector <int> ret;
    ret.resize(n);
    for(int i = 0;i < n;i++){
        vis[i] = 0;
        ret[i] = -1;
        llim[i] = 0;
        rlim[i] = n - 1;
    }
    int l = 0;
    rval[n - 1] = n;
    for(int i = n - 2;~i;i--){
        rval[i] = query(0,i);
        if(!rval[i]){
            l = i + 1;
            break;
        }
    }
    vis[ret[l] = 0] = 1;
    int pre = rval[l];
    for(int i = 0;i < pre;i++){
        rlim[i] = l;
    }
    for(int i = l + 1;i < n;i++){
        int now = rval[i];
        if(now > pre){
            vis[ret[i] = pre] = 1;
        }
        for(int j = pre;j < now;j++){
            rlim[j] = i;
        }
        pre = now;
    }
    pre = (l ? query(l,n - 1) : n);
    for(int i = 0;i < pre;i++){
        llim[i] = l;
    }
    for(int i = l - 1;~i;i--){
        int now = (i ? query(i,n - 1) : n);
        if(now > pre){
            vis[ret[i] = pre] = 1;
        }
        for(int j = pre;j < now;j++){
            llim[j] = i;
        }
        pre = now;
    }
    int ptrl = l,ptrr = l;
    for(int i = 0;i < n;i++){
        if(vis[i]){
            continue;
        }
        while(~ptrl && ~ret[ptrl]){
            ptrl--;
        }
        while(ptrr < n && ~ret[ptrr]){
            ptrr++;
        }
        if(ptrl >= llim[i]){
            ret[ptrl] = i;
        }
        else{
            ret[ptrr] = i;
        }
    }
    return ret;
}
