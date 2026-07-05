/*

    \Zenith/ \Zenith/ \Zenith/

    \Zenith/ \Zenith/ \Zenith/

    \Zenith/ \Zenith/ \Zenith/

*/
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int MAXN=100000;
int C,ans[MAXN],vis[MAXN];
map<pair<int,int>,int>mp;
int qry(int l,int r){
    if(mp.find({l,r})==mp.end())mp[{l,r}]=query(l,r);
    return mp[{l,r}];
}
void init(int c, int t) {
    C=c;return;
}
std::vector<int> perm(int n) {
    memset(vis,0,sizeof(vis));
    memset(ans,0,sizeof(ans));mp.clear();
    set<int>st;st.clear();
    for(int i=0;i<n;i++)st.insert(i);
    /*if(C==9||C==10){
        int t=1;ans[0]=0;st.erase(0);
        for(int i=1;i<n;i++){
            int tmp=qry(0,i);
            if(t!=tmp){
                ans[i]=t;st.erase(i);
                while(t<tmp){
                    t++;
                    if(t==tmp)break;
                    int fw=(*st.lower_bound(0));
                    st.erase(fw);ans[fw]=t;
                }
            }
        }
        vector<int>tt;
        for(int i=0;i<n;i++)tt.push_back(ans[i]);
        return tt;
    }
    if(C==11||C==12){
        int l=0,r=n-1;
        while(l<r){
            int mid=(l+r)>>1;
            if(qry(0,mid)==0)l=mid+1;
            else r=mid;
        }
        st.erase(l);ans[l]=0;
        int t=qry(0,l);
        for(int i=l+1;i<n;i++){
            int tmp=qry(0,i);
            if(tmp!=t)ans[i]=t,t=tmp;
        }
        t=qry(l,n-1);
        for(int i=l-1;i>=0;i--){
            int tmp=qry(i,n-1);
            if(tmp!=t)ans[i]=t,t=tmp;
        }
        vector<int>tt;
        for(int i=0;i<n;i++)tt.push_back(ans[i]);//cout<<ans[i]<<" ";cout<<endl;
        return tt;
    }
    if(C==13||C==14){
        int l=0,r=n-1;
        while(l<r){
            int mid=(l+r)>>1;
            if(qry(0,mid)==0)l=mid+1;
            else r=mid;
        }
        st.erase(l);ans[l]=0;
        int t=1;
        while(l!=0||r!=n-1){
            int fs=qry(l,n-1),tmp;
            if(fs>t){
                int ll=r+1,rr=n-1;
                while(ll!=rr){
                    int mid=(ll+rr)>>1;
                    if(qry(l,mid)!=t)rr=mid;
                    else ll=mid+1;
                }
                r=rr;tmp=qry(l,r);
                ans[r]=t;st.erase(r);
                while(t<tmp){
                    t++;
                    if(t==tmp)break;
                    int fw=(*st.lower_bound(l));
                    assert(fw<=r);
                    st.erase(fw);
                    ans[fw]=t;
                }
            }
            else{
                int ll=0,rr=l-1;
                while(ll<rr){
                    int mid=(ll+rr+1)>>1;
                    if(qry(mid,r)!=t)ll=mid;
                    else rr=mid-1;
                }
                l=ll;tmp=qry(l,r);
                ans[l]=t;st.erase(l);
                while(t<tmp){
                    t++;
                    if(t==tmp)break;
                    int fw=(*st.lower_bound(l));
                    assert(fw<=r);
                    st.erase(fw);
                    ans[fw]=t;
                }
            }
        }
        vector<int>tt;
        for(int i=0;i<n;i++)tt.push_back(ans[i]);
        return tt;
    }*/
    int l=0,r=0;mp[{0,n-1}]=n;
    for(int i=n-1;i>=0;i--)if(qry(0,i)==0){l=r=i+1;break;}
    int mrt=l;
    st.erase(l);ans[l]=0;vis[0]=1;
    int t=qry(l,n-1);
    vector<pair<int,int> >gg;gg.push_back({0,l});
    for(int i=l-1;i>=0;i--){
        int tmp=qry(i,n-1);
        if(tmp!=t){
            ans[i]=t;st.erase(i);vis[t]=1;
            gg.push_back({tmp-1,i});
            t=tmp;
        }
    }
    t=qry(0,l);
    for(int i=l+1;i<n;i++){
        int tmp=qry(0,i);
        if(tmp!=t){
            ans[i]=t;st.erase(i);vis[t]=1;
            gg.push_back({tmp-1,i});
            t=tmp;
        }
    }
    sort(gg.begin(),gg.end());
    int lst=1;
    for(auto i:gg){
        l=min(l,i.second),r=max(r,i.second);
        for(int j=lst+1;j<=i.first;j++){
            if(vis[j])continue;
            vis[j]=1;
            if(i.second<mrt){
                int fw=(*st.lower_bound(l));
                ans[fw]=j;st.erase(fw);
            }
            else{
                int fw=(*prev(st.upper_bound(r)));
                ans[fw]=j;st.erase(fw);
            }
        }
        lst=i.first;
    }
    vector<int>tt;
    for(int i=0;i<n;i++)tt.push_back(ans[i]);//cout<<ans[i]<<" ";cout<<endl;
    return tt;
}

/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static


0 1
6
4 2 3 5 0 1

0 1
10
7 5 3 1 0 2 4 6 8 9

0 1
100
80 79 50 5 83 91 39 28 85 95 30 59 35 18 55 0 15 68 9 4 48 81 14 75 89 23 37 19 52 57 40 62 38 51 13 54 71 76 12 60 44 25 24 78 21 97 8 43 67 45 11 2 32 46 36 6 58 47 3 53 20 99 88 66 42 10 87 49 73 65 93 41 29 72 98 16 84 17 90 31 92 27 63 74 70 69 82 34 22 33 56 1 77 96 61 26 7 86 94 64

*/
