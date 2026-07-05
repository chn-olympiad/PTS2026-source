#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define F(i,k,n) for (int i=k;i<=n;i++)
#define R(i,k,n) for (int i=k;i>=n;i--)
#define mpr make_pair
#define db long double
#define ins insert
#define pu push_back
#define mes(a,b) memset(a,b,sizeof a)
const int N=2e5+10;
const int mod=998244353;
const db eps=1e-9;
//2026 联合省选 JXOI RP++!!!
//GIVE ME E!!!
//N50921913
int a[N];
map<pair<int,int>,int>mp;
map<pair<int,int>,bool>mp2;
queue<int>q;
void init(int c,int t){
    
    return;
}
vector<int> perm(int n){
    mp.clear();
    mp2.clear();
    while (q.size()) q.pop();
    int l=1,r=n;
    int now=n;
    while (now>1){
     //   cout<<l<<' '<<r<<' '<<now<<'\n';
        int gl=-1,gr=-1;
        while (r>l && (gl=(mp2[mpr(l,r-1)]?mp[mpr(l,r-1)]:query(l+1-1,r-1)),(gl==now))){
        //    cout<<l<<' '<<r<<'\n';
            a[l]=q.front();
            q.pop();
            l++;
        }
        while (r>l && (gr=(mp2[mpr(l-1,r-2)]?mp[mpr(l-1,r-2)]:query(l-1,r-1-1)),(gr==now))){
         //   cout<<l<<' '<<r<<'\n';
            a[r]=q.front();
            q.pop();
            r--;
        }
        if (gl>gr){
            a[l]=gl;
            if (now>1)F(i,gl+1,now-1) q.push(i);
            now=gl;
            l++;
          //  cout<<gr<<' '<<query(l-1,r-2)<<'\n';
            if (r-1>=l && gr!=-1) mp2[mpr(l-1,r-2)]=1,mp[mpr(l-1,r-2)]=gr;
       //     cout<<l<<' '<<r<<'\n';
        }
        else{
            a[r]=gr;
            if (now>1)F(i,gr+1,now-1) q.push(i);
            now=gr;
            r--;
            if (r>=l+1 && gl!=-1) mp2[mpr(l,r-1)]=1,mp[mpr(l,r-1)]=gl;
            //cout<<l<<' '<<r<<'\n';
        }
    }
    bool p=0;
    F(i,l,r){
        if (!p && query(i-1,i-1)!=0){
            a[i]=0;
            p=0;
        }
        else{
            a[i]=q.front();
            q.pop();
        }
    }
  //  F(i,1,n) cout<<a[i]<<' ';
    vector<int> ans;
    F(i,1,n) ans.pu(a[i]);
    return ans;
}
/*
0 1
100
56 8 61 15 19 14 52 12 65 86 16 2 48 64 89 26 96 20 1 95 44 4 58 22 24 45 94 29 50 49 70 38 93 33 43 72 40 75 69 54 46 39 76 66 10 83 85 6 88 42 62 23 60 91 71 18 0 59 31 78 51 80 92 13 30 5 97 25 41 77 57 81 47 67 55 21 37 98 36 7 73 90 3 34 84 28 87 35 32 99 74 82 53 11 17 68 9 27 79 63
*/