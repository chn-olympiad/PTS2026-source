#include "perm.h"

void init(int c, int t) {
    return;
}
std::map<std::pair<int,int>,int>m;
int que(int x,int y){
    if(m[{x,y}]!=0)return m[{x,y}];
    else return m[{x,y}]=query(x,y);
}
std::vector<int> perm(int n) {
    m.clear();
    std::vector<int>ans;
    int a[30010],p[30010];
    for(int i=0;i<n;i++)a[i]=-1,p[i]=-1;
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)/2;
        int now=que(l,mid);
        if(now>0)r=mid;
        else l=mid+1;
    }
    a[l]=0;
    p[0]=l;
    int now=1,nl=l,nr=l,x;
    while(now<n){
        if(que(0,nr)>now){
            l=0,r=nl-1;
            while(l<r){
                int mid=(l+r+1)/2;
                x=que(mid,nr);
                if(x>now)l=mid;
                else r=mid-1;
            }
            nl=l;
        }else{
            l=nr+1,r=n-1;
            while(l<r){
                int mid=(l+r)/2;
                x=que(nl,mid);
                if(x>now)r=mid;
                else l=mid+1;
            }
            nr=l;
        }
        a[l]=now;
        p[now]=l;
        int lnow=now+1;
        now=que(nl,nr);
        if(lnow!=now){
            for(int i=nl;i<=nr;i++){
                if(a[i]==-1){
                    a[i]=lnow;
                    lnow++;
                    if(lnow==now)break;
                }
            }
        }
    }
    for(int i=0;i<n;i++)ans.push_back(a[i]);
    return ans;
}