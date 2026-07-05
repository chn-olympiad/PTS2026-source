#include "perm.h"

void init(int c,int t){return ;}

std::vector<int> perm(int n){
    std::vector<int> ans(n,0);
    std::vector<bool> vis(n,0);
    std::vector<bool> res(n,0);

    int p=0;

    for(auto i=n-1,lst=n;i>0;--i){
        int x=query(0,i-1);
        if(x!=lst){
            ans[i]=x;lst=x;
            vis[x]=res[i]=1;
        }
        if(!x){p=i;break;}
    }

    for(auto i=0,lst=n;i<p;++i){
        int x=query(i+1,n-1);
        if(x!=lst){
            ans[i]=x;lst=x;
            vis[x]=res[i]=1;
        }
    }

    if(p==0){vis[0]=res[0]=1;}

    int l=0,r=n-1;
    int pos=n-1;
    
    while(l<r){
        if(ans[l]>ans[r]){
            ++l;
            while(!res[l]){
                while(vis[pos]){--pos;}
                ans[l]=pos;++l;--pos;
            }
        }
        else{
            --r;
            while(!res[r]){
                while(vis[pos]){--pos;}
                ans[r]=pos;--r;--pos;
            }
        }
    }

    return ans;
}