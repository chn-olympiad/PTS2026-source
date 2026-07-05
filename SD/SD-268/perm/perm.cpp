#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    vector<int> ans(n,-1);
    vector<int> pos(n+5,-1);
    // for (int i = 0;i < n;i ++) ans[i]=i;
    int l=0,r=n-1,mid;
    while (l<r){
        mid=(l+r)>>1;
        // cout <<mid<<' '<<query(0,mid)<<'\n';
        if (query(0,mid)>0) r=mid;
        else l=mid+1;
    }
    pos[0]=l;
    int posl,posr;
    posl=posr=l;
    int now=1;
    set<int> s;
    for (int i = 0;i < n;i ++) s.insert(i);
    s.erase(pos[0]);
    for (;now<n;now++){
        if (query(posl,n-1)>now){
            l=posr+1,r=n-1;
            while (l<r){
                mid=(l+r)>>1;
                if (query(posl,mid)>now) r=mid;
                else l=mid+1;
            }
            int val=query(posl,l);
            // cout <<now<<' '<<posl<<' '<<posr<<' '<<val<<' '<<l<<'\n';
            pos[now]=l;
            if (s.find(l)!=s.end()) s.erase(l);
            for (int i = now+1;i < val;i ++){
                auto it=s.lower_bound(l);--it;
                pos[i]=*it;
                s.erase(it);
            }
            now=val-1;
            posr=l;
        }else{
            l=0,r=posl-1;
            while (l<r){
                mid=(l+r+1)>>1;
                if (query(mid,posr)>now) l=mid;
                else r=mid-1;
            }
            int val=query(l,posr);
            // cout <<now<<' '<<posl<<' '<<posr<<' '<<val<<' '<<l<<'\n';
            pos[now]=l;
            if (s.find(l)!=s.end()) s.erase(l);
            for (int i = now+1;i < val;i ++){
                auto it=s.lower_bound(l);
                pos[i]=*it;
                s.erase(it);
            }
            now=val-1;
            posl=l;
        }
        // cout <<now<<'\n';
    }
    for (int i = 0 ;i < n;i ++){
        if (pos[i]==-1){
            pos[i]=*s.begin();
            s.erase(s.begin());
        }
        // if (pos[i]==pos[0]) cout <<i<<' ';
        ans[pos[i]]=i;
    }
    // cout <<'\n';
    // for (int i = 0;i < n;i ++){
        // cout <<ans[i]<<' ';
        // if (ans[i]==0) cout <<i<<"-------";
    // }
    return ans;
}
/*
0 2
4
0 3 1 2
3 
0 2 1

0 1
6
4 2 3 5 0 1
c
01 


0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

*/
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static