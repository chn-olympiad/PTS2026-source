#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
int a[N],C;
void init(int c, int t){C=c;return ;}
#define pii pair<int,int>
map<pii,int>mp;
inline int get(int l,int r){
    if (l>r) return -1;
//    cout <<"query "<<l<<" "<<r<<endl;
    if (mp.count({l,r})) return mp[{l,r}];
    return mp[{l,r}]=query(l-1,r-1);
}
inline int get0(int L,int R){
    int ans=-1;
    int l=L,r=R;
    while(l<=r){
        int mid=l+r>>1;
        if (get(L,mid)>=1) ans=mid,r=mid-1;else l=mid+1;
    }
    return ans;
}
vector<int> perm(int n) {
    mp.clear();
    vector<int>anss;
    set<int>s;
    for (int i=1;i<=n;i++) s.insert(i);
    int l;
    if (C==9||C==10) l=1;
    else l=get0(1,n);int r=l;
    a[l]=0,s.erase(l);
    for (int i=1;i<n;i++){
  //      cout <<l<<" "<<r<<endl;
        int x=-1;
        if (l>1&&get(1,r)>i){
            l--;
            while(get(l,r)<=i) l--;
            a[l]=i,s.erase(l);
            int xx=get(l,r);
            while(xx>i+1){
                int y=*s.lower_bound(l);
                a[y]=i+1;
                s.erase(y);
                i++;
            }
        }
        else{
            r++;
            while(get(l,r)<=i) r++;
            a[r]=i,s.erase(r);
            int xx=get(l,r);
            while(xx>i+1){
                int y=*s.lower_bound(l);
                a[y]=i+1;
                s.erase(y);
                i++;
            }
        }
    }
 //   for (int i=1;i<=n;i++) printf("%d ",a[i]);
    for (int i=1;i<=n;i++) anss.push_back(a[i]);
    return anss;
}
