#include"perm.h"
using namespace std;
int c,t;
void init(int _c, int _t){
    c=_c,t=_t;
    return;
}
vector<int> perm(int n){
    vector<int>q(n);
    int l=0,r=0;
    for(int i=0;i<n;i++){
        if(query(i,i)){
            l=r=i;
            q[i]=-1;
            break;
        }
    }
    for(int i=1;i<n;i++){
        if(query(l,r)>i){
            for(int j=l;j<=r;j++){
                if(!q[j]){
                    q[j]=i;
                    break;
                }
            }
        }
        else{
            int tmp=r+1;
            {
                int x=r+1,y=n-1,mid;
                while(x<y){
                    mid=x+y>>1;
                    if(query(l,mid)<=i)x=mid+1;
                    else y=mid;
                }
                tmp=y;
                if(query(l,tmp)<=i)tmp=n;
            }
            if(tmp<n){
                q[tmp]=i;
                r=tmp;
                continue;
            }
            tmp=l-1;
            {
                int x=0,y=l-1,mid;
                while(x<y){
                    mid=x+y+1>>1;
                    if(query(mid,r)<=i)y=mid-1;
                    else x=mid;
                }
                tmp=x;
                if(query(tmp,r)<=i)tmp=-1;
            }
            if(tmp>=0){
                q[tmp]=i;
                l=tmp;
                continue;
            }
        }
    }
    for(int i=0;i<n;i++){
        if(q[i]==-1){
            q[i]=0;
            break;
        }
    }
    return q;
}
