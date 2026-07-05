#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

using ll = long long;

int C;

void init(int c,int t){
    C=c;
    return;
}
int query(int l,int r);

const int N = 3e4+4;

int lf[N],vis[N],p[N],lb[N],rb[N];

int ask(int l,int r){
    int res=query(l-1,r-1);
    return res;
}

vector<int> perm(int n){
    for (int i=0; i<=n; i++){
        lf[i]=-1,vis[i]=0,p[i]=-1;
        lb[i]=rb[i]=-1;
    }
    // get 0
    int l=0,r=n+1;
    if (C==9 || C==10){
        r=1;
    }
    else{
        while (l+1<r){
            int mid=l+r>>1;
            int d=ask(1,mid);
            if (lf[mid]==-1) lf[mid]=d;
            if (lf[mid]) r=mid;
            else l=mid;
        }
    }
    p[r]=0,vis[0]=1;
    int L=r,R=r,lst=1,cur=1;
    while (cur<n){
        int lt=-1;
        if (r!=1){
            if (lf[R]!=-1) lt=lf[R];
            else lt=lf[R]=ask(1,R);
        }
        else lt=lst;
        if (lt!=lst){
            // cur on the left side!
            while (true){
                L--;
                lst=ask(L,R);
                if (lst>cur){
                    break;
                }
            }
            p[L]=cur;
            vis[cur]=1;
        }
        else{
            // cur on the right side!
            while (true){
                R++;
                lst=ask(L,R);
                if (lst>cur){
                    break;
                }
            }
            p[R]=cur;
            vis[cur]=1;
        }
        for (int i=cur+1; i<lst; i++){
            lb[i]=L,rb[i]=R;
        }
        cur=lst;
    }
    set<int> st;
    for (int i=1; i<=n; i++){
        if (p[i]==-1) st.insert(i);
    }
    for (int i=0; i<n; i++){
        if (vis[i]) continue;
        auto it=st.lower_bound(lb[i]);
        p[*it]=i;
        st.erase(it);
    }
    vector<int> res;
    for (int i=1; i<=n; i++){
        res.push_back(p[i]);
    }
    return res;
}

/*
- x,y,n,m
- open the warnings
- memory limit and array bounds
*/