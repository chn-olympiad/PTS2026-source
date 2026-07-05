#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
int sid;
vector<int>ans,f,g;
set<int>st;
vector<int>perm(int n){
    ans.clear(),st.clear(),f.clear(),g.clear();
    for(int i=0;i<n;++i)st.insert(i),ans.push_back(0),f.push_back(0),g.push_back(0);
    int l=0,r=0,lst=0;
    f[n-1]=g[0]=n;
    for(int i=n-2;i>=0;--i){
        f[i]=query(0,i);
        if(!f[i]){
            l=r=i+1;
            break;
        }
    }
    for(int i=1;i<=l;++i)g[i]=query(i,n-1);
    st.erase(l);
    for(int i=1;i<n;++i){
        // cout<<"  "<<i<<' '<<l<<' '<<r<<' '<<f[r]<<' '<<g[l]<<endl;
        int p;
        if(f[r]==i){
            for(int j=r+1;j<n;++j)
                if(f[j]>i){
                    r=p=j;
                    break;
                }
        }else if(g[l]==i){
            for(int j=l-1;j>=0;--j)
                if(g[j]>i){
                    l=p=j;
                    break;
                }
        }else p=*st.upper_bound(l);
        st.erase(p),ans[p]=i;
    }
    // for(int i:ans)cout<<i<<' ';
    // puts("");
    return ans;
}
void init(int c,int t){
    sid=c;
}