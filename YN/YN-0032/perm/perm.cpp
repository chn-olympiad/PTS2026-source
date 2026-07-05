#include "perm.h"
using namespace std;
const int N=3e4+5,INF=1e9;
bool v[N],flag;
int a[N],av[N],rav[N],bj;
vector<int> res,ans;
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    fill(v,v+n,0);
    fill(a,a+n,INF);
    fill(av,av+n,0);
    fill(rav,rav+n,0);
    res.clear();
    ans.clear();
    bj=0;flag=0;
    for(int i=1;i<n;i++){
        int now=query(i,n-1);
        if(now==0){
            bj=i-1;
            a[i-1]=now;
            v[now]=1;
            flag=1;
            break;
        }
        av[i]=now;
        if(!v[now]){
            a[i-1]=now;
            v[now]=1;
        }
    }
    if(flag)
    for(int i=n-2;i>=bj;i--){
        int now=query(0,i);
        rav[i]=now;
        if(!v[now]){
            a[i+1]=now;
            v[now]=1;
        }
    }
    for(int i=0;i<n;i++){
        if(!v[i]){
            res.push_back(i);
        }
    }
    for(int i=0;i<n;i++){
        if(a[i]==INF){
            int mx=max(av[i],rav[i]);
            auto it=lower_bound(res.begin(),res.end()-1,mx);
            a[i]=res[it-res.begin()];
            res.erase(it);
        }
    }
    for(int i=0;i<n;i++){
        ans.push_back(a[i]);
    }
    return ans;
}

