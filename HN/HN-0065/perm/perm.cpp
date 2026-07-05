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
int a[N] , pre[N] , suf[N] , n;
int findL(int x,int r){
    int l = 0 , res = 0;
    while(l <= r){
        int mid = l + r >> 1;
        if(suf[mid] >= x)l = mid + 1 , res = mid;
        else r = mid - 1;
    }
    return res;
}
int findR(int x,int l){
    int r = n - 1 , res = 0;
    while(l <= r){
        int mid = l + r >> 1;
        if(pre[mid] >= x)r = mid - 1 , res = mid;
        else l = mid + 1;
    }
    return res;
}
void init(int c, int t) {
    //fre("perm");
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
* 
好无聊
真tm服了这T2是个什么sb东西
前1h获得100
后4h获得12 * 25% = 2.4
气笑了
* 
5 7 2 4
(5 + 7) * (4 - 2) = 24

9 6 4 9
4 * 6 * 9 / 9

10 2 8 3
2 * 3 + 8 + 10

12 7 4 9
12 * (4 - 9 + 7)

11 11 7 5
11 + 11 + 7 - 5

12 1 12 2
12 + 12 * (2 - 1)

5 10 2 6
10 / 5 * 2 * 6

6 8 1 8
(8 - 6 + 1) * 8

6 5 5 2
5 ^ 2 - (6 - 5)

9 8 7 7
这算不出来吧

10 8 5 6
6 * 8 / (10 / 5)

1 12 10 12
(12 - 10) * 12 * 1

6 12 3 7
12 * (3 + 6 - 7)

1 6 8 11
(1 + 11) * (8 - 6)

2 12 6 9
12 * 6 / sqrt(9 , 2)

1 2 9 10
不是吧

1 6 7 8
无敌了

差不多了，跑了
*/
