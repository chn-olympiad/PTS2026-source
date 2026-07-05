#include <iostream>
#include <stack>
#include <unordered_map>
#define mkp make_pair
#define pii pair<int,int>
#include "perm.h"
using namespace std;

const int N=30005;

int c;
void init(int _c,int t){
    c=_c;
}

int n,a[N],k;
vector<int> need[N];
struct HashF{
    const unsigned operator()(const pii& x) const{
        return (unsigned)(11451497)*x.first+(unsigned)(x.second);
    }
};unordered_map<pii,int,HashF> vis;
int mquery(int l,int r){
    if(!vis[mkp(l,r)]) vis[mkp(l,r)]=query(l-1,r-1)+1;
    return vis[mkp(l,r)]-1;
}
int bs(int s,int t,int cmex){
    //cout<<"dddd: "<<s<<' '<<t<<' '<<n<<' '<<cmex<<endl;
    if(mquery(s,n)>cmex){
        int l=t,r=n,c;
        while(r>l){
            int mid=(l+r)/2;
            int _c=mquery(s,mid);
            //cout<<"====--> "<<l<<' '<<r<<' '<<mid<<' '<<_c<<endl;
            if(_c>cmex){
                c=_c;
                r=mid;
            }else{
                l=mid+1;
            }
        }k=mquery(s,r);return r;
    }else{
        int l=1,r=s,c;
        while(r>l){
            int mid=(l+r+1)/2;
            int _c=mquery(mid,t);
            //cout<<"====-->2 "<<l<<' '<<r<<' '<<mid<<' '<<t<<' '<<_c<<endl;
            if(_c>cmex){
                c=_c;
                l=mid;
            }else{
                r=mid-1;
            }
        }k=mquery(l,t);return l;
    }
}
vector<int> perm(int _n){
    n=_n;
    for(int i=1;i<=n;++i){
        need[i].clear();
        a[i]=-1;
    }vis.clear();

    int l,r;
    if(9<=c && c<=10) l=r=1;
    else l=r=bs(1,1,0);
    a[l]=0;k=1;
    while(k<=n-1){
    //for(int i=1;i<=5;++i){
        int ck=k;
        int nb=bs(l,r,ck);
        //cout<<"bdgfsg---> "<<l<<' '<<r<<' '<<ck<<' '<<k<<' '<<nb<<'\n';
        a[nb]=ck;

        if(nb<l){
            l=nb;
        }else{
            r=nb;
        }for(int i=ck+1;i<k;++i) need[l].push_back(i);
    }

    stack<int> stk;
    //cout<<"my answer: ";
    for(int i=1;i<=n;++i){
        for(int j=need[i].size()-1;j>=0;--j){
            int x=need[i][j];
            stk.push(x);
            //<<"append "<<x<<" on #"<<i<<endl;
        }if(a[i]==-1){
            a[i]=stk.top();
            stk.pop();
        }//cout<<"a["<<i<<"]="<<a[i]<<endl;
    }//cout<<'\n';

    vector<int> ret;
    for(int i=1;i<=n;++i){
        ret.push_back(a[i]);
    }return ret;
}
