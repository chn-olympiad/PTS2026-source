#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define ll long long
#define i28 __int128
#define ffor(i,j,k) for(ll i=(j);i<=(k);i++)
#define rfor(i,j,k) for(ll i=(k);i>=(j);i--)
#define vec vector
#define que queue
#define deq deque
#define pq periorty_queue
#define pb push_back
#define pf push_fronht
#define pob pop_back
#define pof pop_front
#define sta stack
#define gc getchar_unlocked
#define fi first
#define se second
#define fr front
#define ba back
#define pii pair<int,int>
#define __ " "
map<pii,int>m,a;
//我常常追忆 perm，但 perm 不常常追忆我
int qry(int l,int r){
    if(l>r)swap(l,r);
    if(a[{l,r}] == 1){
        return m[{l,r}];
    }
    //cout<<l<<__<<r<<endl;
    // int x;
    // cin>>x;
    int x = query(l,r);
    //cout<<x<<endl;
    a[{l,r}] = 1;
    m[{l,r}] = x;
    return x;
}
bool dan = 0;
void init(int c, int t) {
    if(c == 11 || c== 12)dan = 1;
    return;
}
std::vector<int> perm(int n) {
    a.clear(),m.clear();
    a[{0,n-1}] = 1,m[{0,n-1}] = n;
    if(dan){
        vec<int>ans(n,-1);
        int r=n-1;
        ans[0] = qry(1,n-1);
        if(ans[0]!=n-1){
            ans[n-1] = n-1;
            r--;
        }
        ffor(l,1,n-1){
            if(l == r){
                ans[l] = 0;
                break;
            }
            ll x = qry(l+1,r);
            ans[l] = x;
            if(ans[l-1]-x>1){
                ll y = 1;
                while(ans[l-1]-x>1){
                    x++;
                    ans[r] = ans[l-1]-y;y++;
                    r--;
                }
            }
        }
        return ans;
    }
    vec<int>ans(n,-1);
    ll l1=0,r1=n-1;
    while(l1<r1){
        ll mid = (l1+r1)>>1;
        if(qry(l1,mid) == 0){
            l1 = mid+1;
        }else r1 = mid;
    }
    ans[l1] = 0;ll id0 = l1;
    
    ll l2,r2,lm = id0,rm = id0,lx=id0-1,rx=id0+1;
    int flag = -1;//上一个锁定的区间
    ll mex = 1;
    ffor(i,1,n-1){
        if(mex > i){
            while(rx<n&&ans[rx]!=-1)rx++;
            while(lx>=0&&ans[lx]!=-1)lx--;
            if(flag == 1){//left
                l2 = rm+1,r2 = n-1;
                if(qry(lm,rm)>i){//无解
                    if(rx < rm && rx<n){
                        ans[rx] = i;
                        rx++;
                        continue;
                    }else{
                        ans[lx] = i;
                        lx--;
                        continue;
                    }
                }
                while(l2<r2){
                    ll mid = (l2+r2)>>1;
                    if(qry(l1,mid)>i){//定然包含
                        r2 = mid;
                    }else{
                        l2 = mid+1;
                    }
                }
                ans[l2] = i;
                rm = l2;
                flag = 2;
            }else{
                r1 = lm-1;l1 = 0;
                if(qry(lm,rm)>i){//无解
                    if(rx < rm){
                        ans[rx] = i;
                        rx++;
                        continue;
                    }else{
                        ans[lx] = i;
                        lx--;
                        continue;
                    }
                }
                while(l1<r1){
                    ll mid = (l1+r1)>>1;
                    if(qry(mid,r2)>i){
                        l1 = mid;
                    }else{
                        r1 = mid-1;
                    }
                }
                ans[l1] = i;
                lm = l1;
                flag = 1;
            }
            mex = qry(lm,rm);
        }else{
            if(qry(0,rm)>i){
                l1=0,r1=lm-1;
                while(l1<=r1){
                    ll mid = (l1+r1)>>1;
                    if(qry(mid,rm) > i){
                        l1 = mid+1;
                    }else{
                        r1 = mid-1;
                    }
                }
                ans[r1] = i;
                lm = r1;
                mex = qry(lm,rm);
                flag = 1;
            }else{
                l2 = rm+1,r2 = n-1;
                while(l2<=r2){
                    ll mid = (l2+r2)>>1;
                    if(qry(lm,mid) > i){
                        r2 = mid-1;
                    }else{
                        l2 = mid+1;
                    }
                }
                ans[l2] = i;
                rm = l2;
                mex = qry(lm,rm);
                flag = 2;
            }
        }
    }
    return ans;
}
