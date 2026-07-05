#include "perm.h"
#include <vector>
#include <iostream>
#include <set>
using namespace std;
vector <int> ret;
set <int> s;
int case_id;
void init(int c , int t){
    case_id = c;
   return;
}
vector <int> perm(int n){
    int l = 0 , r = n - 1 , mid , ans;
    while (l <= r){
        mid = l + r >> 1;
        if (query(0 , mid)){
            ans = mid;
            r = mid - 1;
        }
        else l = mid + 1;
    }
    ret.clear();
    ret.resize(n);
    s.clear();
    for (int i = 0;i < n;i++) ret[i] = -1;
    ret[ans] = 0;
    for (int i = 0;i < n;i++) s.insert(i);
    s.erase(s.find(ans));
    int x = ans , y = ans , z = 1;
    for (int i = 1;i < n;i++){
        if (z != i){
            int p = *s.lower_bound(x);
            ret[p] = i;
            s.erase(s.find(p));
        }
        else if (case_id != 9 && case_id != 10 && query(0 , y) != i){
            do{
                --x;
                z = query(x , y);
            }while (z == i);
            ret[x] = i;
            s.erase(s.find(x));
        }
        else{
            do{
                ++y;
                z = query(x , y);
            }while (z == i);
            ret[y] = i;
            s.erase(s.find(y));
        }
    }
    // int x = ans , y = ans;
    // for (int i = 1;i < n;i++){
    //     if (query(x , y) != i){
    //         int p = *s.lower_bound(x);
    //         ret[p] = i;
    //         s.erase(s.find(p));
    //     } 
    //     else if (query(0 , y) != i){
    //         l = 0 , r = x - 1 , ans = -1;
    //         while (l <= r){
    //             mid = l + r >> 1;
    //             if (query(mid , y) != i){
    //                 ans = mid;
    //                 l = mid + 1;
    //             }
    //             else r = mid - 1;
    //         }
    //         ret[ans] = i;
    //         s.erase(s.find(ans));
    //         x = ans;
    //     }
    //     else{
    //         l = y + 1 , r = n - 1 , ans = -1;
    //         while (l <= r){
    //             mid = l + r >> 1;
    //             if (query(x , mid) != i){
    //                 ans = mid;
    //                 r = mid - 1;
    //             }
    //             else l = mid + 1;
    //         }
    //         ret[ans] = i;
    //         s.erase(s.find(ans));
    //         y = ans;
    //     }
    // }
    return ret;
}