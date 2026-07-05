#include "perm.h"
const int N=30009;
int l,r,st[N],ts,f[N],g[N];
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> ans(n);
    l=r=0;
    for(int i=n-2;i>=0;i--){
        f[i]=query(0,i);
        if(f[i]==0){
            l=r=i+1;
            ans[i+1]=0;
            for(int j=1;j<=i+1;j++)g[j]=query(j,n-1);
            break;
        }
    }
    g[0]=f[n-1]=n;
    for(int i=1;i<n;i++){
        if(g[l]>i&&f[r]>i){
            ans[st[ts]]=i;
            ts--;
        }
        else if(f[r]>i){
            while(g[l]<=i){
                l--;
                st[++ts]=l;
            }
            ans[st[ts]]=i;
            ts--;
        }
        else{
            while(f[r]<=i){
                r++;
                st[++ts]=r;
            }
            ans[st[ts]]=i;
            ts--;
        }
    }
    return ans;
}
