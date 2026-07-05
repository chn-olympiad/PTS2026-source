#include "perm.h"
void init(int c,int t) {
    return;
}
std::vector<int> perm(int n){
    std::vector<int>ans;
    ans.resize(n,0);
    int l=0,r=n-1;
    while(l!=r){
        int mid=(l+r)>>1;
        int q1=query(l,mid),q2=query(mid+1,r);
        if(q1) r=mid;
        else l=mid+1;
    }
    int top=1,zero=l;
    while(l || r!=n-1){
        if(query(0,r)!=top){
            for(int i=l-1;i>=0;i--){
                int q=query(i,r);
                if(q!=top){
                    ans[i]=top;
                    for(int j=i+1,k=top+1;j<l,k<q;j++)
                        if(!ans[j] && j!=zero){
                            ans[j]=k;
                            ++k;
                        }
                    l=i;top=q;
                    break;
                }
            }
        }
        else{
            for(int i=r+1;i<n;i++){
                int q=query(l,i);
                if(q!=top){
                    ans[i]=top;
                    for(int j=i-1,k=top+1;j>r,k<q;j--)
                        if(!ans[j] && j!=zero){
                            ans[j]=k;
                            ++k;
                        }
                    r=i;top=q;
                    break;
                }
            }
        }

    }
    return ans;
}
