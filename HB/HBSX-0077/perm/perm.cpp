#include "perm.h"

int cc;
int ans[30010];
void init(int c, int t) {
    cc=c;
    return;
}
std::vector<int> edg;
std::vector<int> perm(int n) {
    //if(cc==1||cc==2||cc==3)
    for(int i=0;i<n;i++){
        ans[i]=-1;
    }
    edg.clear();
    int u=0,v=0;
    for(int i=0;i<n;i++){
        if(i==0){
            int l=0,r=n-1;
            while(l<r){
                int mid=(l+r)>>1;
                if(query(l,mid)>0){
                    r=mid;
                }else l=mid+1;
            }
            ans[l]=0;
            u=v=l;
        }else{
            int quv=query(u,v);
            if(quv>i){
                for(int j=u;j<=v;j++){
                    if(ans[j]==-1){
                        ans[j]=i;
                        if(quv>i+1&&v-u>i) i++;
                        else break;
                    }
                }
            }
            else if(query(0,v)>i){
                int l=0,r=u-1;
                while(l<r){
                    int mid=(l+r+1)>>1;
                    if(query(mid,v)>i){
                        l=mid;
                    }else r=mid-1;
                }
                ans[l]=i;
                u=l;
            }else{
                int l=v+1,r=n-1;
                while(l<r){
                    int mid=(l+r)>>1;
                    if(query(u,mid)>i){
                        r=mid;
                    }else l=mid+1;
                }
                ans[l]=i;
                v=l;
            }
        }
    }
    for(int i=0;i<n;i++){
        edg.push_back(ans[i]);
    }
    return edg;
}
