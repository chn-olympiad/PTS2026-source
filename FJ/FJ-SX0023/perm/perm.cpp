#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=2e5+10;
void init(int c,int t);
std::vector<int> perm(int n);
int query(int l, int r);

void init(int c,int t){
    //Perfect Cherry Blossom
    return;
}

int tbd[N],cnt,vis[N];
std::vector<int> perm(int n){
    int l=1,r=n,p,q; cnt=0;
    vector<int>ans; ans.resize(n);
    for(int i=0;i<=n;i++) vis[i]=0;
    p=query(l,r-1);
    q=query(l-1,r-2);
    vis[p]=vis[q]=1; ans[l-1]=p; ans[r-1]=q;

    while(r-l>=2){
        if(p>q){
            l++;
            int tmp=query(l,r-1);
            if(tmp==p){
                tbd[++cnt]=l;
            }else{
                ans[l-1]=tmp;
                vis[tmp]=1;
                p=tmp;
            }
        }else{
            r--;
            int tmp=query(l-1,r-2);
            if(tmp==q){
                tbd[++cnt]=r;
            }else{
                ans[r-1]=tmp;
                vis[tmp]=1;
                q=tmp;
            }
        }
    }

    int pos=n;
    for(int i=1;i<=cnt;i++){
        while(vis[pos-1]) pos--;
        ans[tbd[i]-1]=pos-1; vis[pos-1]=1;
    }
    //for(int i=1;i<=n;i++) cout<<ans[i]<<"\n";

    return ans;
}
