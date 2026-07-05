#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4;
int mn[N+5],at[N+5],s[N+5];
void init(int c,int t){
    return;
}
vector<int> perm(int n){
    vector<int> ret(n); int cnt=0;
    for(int i=0;i<n;i++) at[i]=-1;
    for(int i=0;i<n-1;i++){
        mn[i]=query(i+1,n-1);
        if(mn[i]==0){at[0]=i; break;}
    }
    if(at[0]==-1) at[0]=n-1;
    for(int i=n-1;i>at[0];i--) mn[i]=query(0,i-1);
    for(int i=0;i<at[0];i++){
        if(i==0||mn[i-1]!=mn[i]) at[mn[i]]=i;
    }
    for(int i=n-1;i>at[0];i--){
        if(i==n-1||mn[i+1]!=mn[i]) at[mn[i]]=i;
    }
    for(int i=0;i<n;i++){
        if(at[i]==-1) s[++cnt]=i;
        else ret[at[i]]=i;
    }
    int l=at[0],r=at[0],pp=1;
    for(int i=1;i<n;i++){
        if(at[i]==-1) continue;
        if(at[0]<at[i]){
            r++; while(r<at[i]) ret[r]=s[pp++],r++;
        }
        else{
            l--; while(at[i]<l) ret[l]=s[pp++],l--;
        }
    }
    return ret;
}