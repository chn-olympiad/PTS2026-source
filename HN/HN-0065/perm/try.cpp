#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define f(i , l , r) for(int i = l;i <= r;i ++)
#define d(i , l , r) for(int i = r;i >= l;i --)
#define pii pair<int , int>
#define fi first
#define sc second
#define lowbit(x) ((x) & -(x))
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout)
const int N = 1e6 + 10;
int a[N] , pre[N] , suf[N] , n , f[N] , t[N];
int query(int l,int r){
    int mex = 0;
    f(i , 0 , n - 1)t[i] = 0;
    f(i , l , r)t[f[i]] ++;
    while(t[mex])mex++;
    return mex;
}
int findL(int x,int r){
    int l = 0 , res = 0;
    r --;
    while(l <= r){
        int mid = l + r >> 1;
        if(suf[mid] >= x)l = mid + 1 , res = mid;
        else r = mid - 1;
    }
    return res;
}
int findR(int x,int l){
    int r = n - 1 , res = 0;
    l ++;
    while(l <= r){
        int mid = l + r >> 1;
        if(pre[mid] >= x)r = mid - 1 , res = mid;
        else l = mid + 1;
    }
    return res;
}
void init(int c, int t) {
    return;
}
vector<int> perm(int len) {
    n = len;
    set<int>s;
    vector<int> ans;
    f(i , 0 , n-1)s.insert(i);
    int zero = findL(1 , n);
    pre[n] = suf[0] = n;
    d(i , 0 , n-1){
        pre[i] = query(0 , i);
        if(pre[i] == 0){
            zero = i+1;
            break;
        }
    }
    f(i , 1 , zero)suf[i] = query(i , n - 1);
    int p1 = zero , p2 = zero;
    a[zero] = 0 , s.erase(zero);
    f(i , 1 , n - 1){
        if(pre[p2] > i && suf[p1] > i){
            int pos = *s.lower_bound(p1);
            a[pos] = i , s.erase(pos);
        }
        else if(pre[p2] > i)p1 = findL(i + 1 , p1) , a[p1] = i , s.erase(p1);
        else p2 = findR(i + 1 , p2) , a[p2] = i , s.erase(p2);
        // cout << p1 << " " << p2 << "\n";
    }
    ans.clear();
    f(i , 0 , n - 1)ans.push_back(a[i]);
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/
int t1[N] , t2[N];
bool check(){
    int mex1 = 0 , mex2 = 0;
    f(i , 0 , n)t1[i] = t2[i] = 0;
    f(i , 0 , n - 1){
        t1[f[i]] = 1 , t2[a[i]] = 1;
        while(t1[mex1])mex1 ++;
        while(t2[mex2])mex2 ++;
        if(mex1 != mex2)return false;
    }
    f(i , 0 , n)t1[i] = t2[i] = 0;
    mex1 = mex2 = 0;
    d(i , 0 , n - 1){
        t1[f[i]] = 1 , t2[a[i]] = 1;
        while(t1[mex1])mex1 ++;
        while(t2[mex2])mex2 ++;
        if(mex1 != mex2)return false;
    }
    return true;
}
signed main(){
	fre("perm2");
    int c , T;
    cin >> c >> T;
    while(T --){
        int n;cin >> n;
        f(i , 0 , n - 1)cin >> f[i];
        vector<int>ans = perm(n);
        //f(i , 0 , n - 1)cout << a[i] << " ";cout << "\n";
        for(int x : ans)cout << x << " ";cout << "\n";
        cout << check() << "\n";
    }
}
