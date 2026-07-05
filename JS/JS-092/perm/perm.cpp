#include "perm.h"
#include<bits/stdc++.h>
#define vec vector<int>
using namespace std;
const int N=30005;
vec ans;
set<int> st;
void init(int c,int t){
}
// vec perm(int n){
//     ans.clear();
//     st.clear();
//     ans.resize(n);
//     for(int i=0;i<n;++i)
//         st.insert(i);
//     int p=-1;
//     for(int i=14;i>=0;--i){
//         if(p+(1<<i)>n-1)continue;
//         if(query(0,p+(1<<i))==0)p+=(1<<i);
//     }int l=p+1,r=p+1;
//     ans[p+1]=0;
//     st.erase(st.find(p+1));
//     for(int q=1;q<n;){
//         bool left=0;
//         if(l==0)left=0;
//         else if(r==n-1)left=1;
//         else if(l-0>n-1-r)
//             left=(query(0,r)>q);
//         else left=1-(query(l,n-1)>q);
//         if(left){
//             int L=l,x=0;
//             while((x=query(L-1,r))<=q)--L;--L;
//             ans[L]=q,st.erase(st.find(L));
//             for(int i=q+1;i<x;++i){
//                 int y=*st.lower_bound(L);
//                 ans[y]=i,st.erase(st.find(y));
//             }q=x;l=L;
//         }else{
//             int R=r,x=0;
//             while((x=query(l,R+1))<=q)++R;++R;
//             ans[R]=q,st.erase(st.find(R));
//             for(int i=q+1;i<x;++i){
//                 int y=*(--st.upper_bound(R));
//                 ans[y]=i,st.erase(st.find(y));
//             }q=x;r=R;
//         }
//     }return ans;
// }
int a[N],b[N];
vec perm(int n){
    ans.clear();
    st.clear();
    ans.resize(n);
    for(int i=0;i<n;++i)
        st.insert(i);
    // for(int i=14;i>=0;--i){
    //     if(p+(1<<i)>n-1)continue;
    //     if(query(0,p+(1<<i))==0)p+=(1<<i);
    // }++p;
    // int l=p,r=p;
    // ans[p]=0;
    // st.erase(st.find(p));
    // for(int i=0;i<n;++i){
    //     if(i<p)a[i]=query(i,n-1);
    //     if(i>p)b[i]=query(0,i);
    // }
    int p=0;
    for(int i=n-2;i>=0;--i){
        b[i]=query(0,i);
        if(b[i]==0){p=i+1;break;}
    }for(int i=1;i<=p;++i)
        a[i]=query(i,n-1);
    a[0]=b[n-1]=n;
    int l=p,r=p;
    ans[p]=0;
    st.erase(st.find(p));
    for(int q=1;q<n;++q){
        if(a[l]>q&&b[r]>q){
            int y=*st.lower_bound(l);
            ans[y]=q,st.erase(st.find(y));
            continue;
        }bool left=0;
        if(l==0)left=0;
        else if(r==n-1)left=1;
        else left=(b[r]>q);
        if(left){
            int L=l,x=0;
            while((x=a[L-1])<=q)--L;--L;
            ans[L]=q,st.erase(st.find(L));
            l=L;
        }else{
            int R=r,x=0;
            while((x=b[R+1])<=q)++R;++R;
            ans[R]=q,st.erase(st.find(R));
            r=R;
        }
    }return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static 39.292893219