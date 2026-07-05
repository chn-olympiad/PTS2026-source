#include<bits/stdc++.h>
using namespace std ;
#include "perm.h"
const int N = 3e4 + 10 ;
bool fl = 0 ;
void init(int c, int t) {fl = c == 11 || c == 12 ; return ;}
int a[N] ;
map<pair<int,int> , int > mem; 
int get(int l , int r ) {
    if(mem.count({l , r})) return mem[{l , r}] ;
    else return mem[{l , r}] = query(l - 1, r - 1) ;
}
vector<int> perm(int n) {
    mem.clear();
    for(int i = 1 ; i <=n; i ++ ) a[i] = 0 ;
    int l = 1 , r = n , pos0 ;
    while( l <= r) {
        int mi = l + r >> 1 ;
        if(get(1 , mi)) pos0 = mi , r = mi - 1;
        else l = mi + 1 ;
    }
    int nowl , nowr ;
    nowl = nowr = pos0 ;
    if(fl) {
        for(int i = 1 ; i < n ; i ++ ) {
            bool ok = 0;
            if(nowr > n ) ok = 1 ; 
            else {
                if(nowl > 1) {
                    int g = get(nowl - 1 , nowr ) ;
                    if(g == i + 1) ok = 1 ;
                }
            } 
            if(ok) nowl -- , a[nowl] = i ;
            else nowr ++ , a[nowr] = i ;
        }
        vector<int> v ;
        for(int i = 1 ; i <= n ; i ++ ) v.push_back(a[i]) ;
        return v; 
    }
    set<int> ls , rs ;
    for(int i = 1 ; i < n ; ) {
        if(get(1 , nowr) > i) {
            while(get(nowl , nowr) <= i ) nowl -- , ls.insert(nowl) ;
            int h = get(nowl, nowr) ;
            for(int j = i ; j < h ; j ++ ) {
                if(ls.size()) {
                    int ub = *ls.begin() ;
                    ls.erase(ub) ;
                    a[ub] = j ;
                }else {
                    int ub = *rs.begin() ;
                    rs.erase(ub) ;
                    a[ub] = j ;
                }
            }
            i = h ;
        }else {
            while(get(nowl , nowr) <= i ) nowr ++ , rs.insert(nowr) ;
            int h = get(nowl, nowr) ;
            for(int j = i ; j < h ; j ++ ) {
                if(rs.size()) {
                    int ub = *rs.rbegin() ;
                    rs.erase(ub) ;
                    a[ub] = j ;
                }else {
                    int ub = *ls.rbegin() ;
                    ls.erase(ub) ;
                    a[ub] = j ;
                }
            } i = h ;
        }
    }
    vector<int> v ;
    for(int i = 1 ; i <= n ; i ++ ) v.push_back(a[i]) ;// cout << a[i] << ' ' ;
    return v; 
}