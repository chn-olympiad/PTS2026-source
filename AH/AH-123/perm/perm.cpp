#include<bits/stdc++.h>
#include "perm.h"
#define int long long
using namespace std;
vector<int> ans;
bool f[30005];
void init(int c,int t){
    return;
}
int query(int l,int r);
vector<int> perm(int n){
    memset(f,false,sizeof(f));
    vector<int> ans(n);
    int to;
    for(int i=n-2,la=-1;i;i--){
        int tmp=query(1,i);
        if(tmp==la){
            to=i+1;
            break;
        }
        ans[i]=tmp;
        f[tmp]=true;
    }
    for(int i=1,la=-1;i<to;i++){
        int tmp=query(i,n-1);
        if(tmp==la){
            la=-1;
            for(i;i<to;i++){
                while(f[++la]);
                ans[i]=la;
                f[la]=true;
            }
        }
        ans[i]=tmp;
        f[tmp]=true;
    }
    return ans;
}
