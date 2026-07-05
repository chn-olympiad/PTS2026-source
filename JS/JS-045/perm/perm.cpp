#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 1e6 + 5;
void init(int c, int t){

}
vector<int> perm(int n){
    int l = 0,r = n - 1,cur = n;
    vector<int>pos(n,-1);
    vector<int>ans(n);
    set<int>st;
    for(int i=0;i<n;++i) st.insert(i);
    ans[l] = query(l+1,r), ans[r] = query(l,r-1);
    st.erase(ans[l]); st.erase(ans[r]);
    while(l+1<r){
        if(ans[l]<ans[r]){
            cur = min(cur,ans[r]);
            int x = query(l,r-2);//
            if(x<cur) ans[r-1] = x;
            else ans[r-1] = *st.rbegin();
            st.erase(ans[--r]);
        }
        else{
            cur = min(cur,ans[l]);
            int x = query(l+2,r);
            if(x<cur) ans[l+1] = x;
            else ans[l+1] = *st.rbegin();
            st.erase(ans[++l]);
        }
    }
    return ans;
}
// if n is odd !!!
