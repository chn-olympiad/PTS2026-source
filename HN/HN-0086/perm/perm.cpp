#include "perm.h"
#include <map>
#include <utility>

namespace L0_0{
    int c, t;
    std::map<int, int> mp[30000];
    void init(int C, int T){c = C, t = T;}
    void clear(){
        for(auto &i: mp) i.clear();
    }
    int ask(int l, int r){
        if (mp[l].count(r)) return mp[l][r];
        //std::cout<<l<<' '<<r<<'\n';
        return mp[l][r] = query(l, r);
    }
    int find_zero(int n){
        int l=0, r=n-1;
        while(l<r){
            int mid = l + r >> 1;
            if (ask(l, mid)) r = mid;
            else l = mid+1;
        }
        return l;
    }
}

void init(int c, int t){L0_0::init(c, t);}

std::vector<int> perm(int n){
    if (L0_0::c==11 || L0_0::c==12){
        std::vector<int> p(n, 0);
        int i=0;
        while(i<n-2){
            p[i] = query(i+1, n-1);
            if (p[i]==0){
                break;
            }
            ++i;
        }
        for(int j=n-1;j>i;--j){
            p[j] = query(0, j-1);
        }
        return p;
    }
    using namespace L0_0;
    // Step 0: clear
    clear();
    std::vector<int> p(n, 0), need(0);
    // Step 1: Find 0
    int zero = find_zero(n);
    p[zero] = 0;
    // Step 2: Find 1
    int l = zero, r = zero, find = 1;
    while(l > 0 || r < n-1){
        if (ask(0, r) >= find+1) {
            // To left
            int ql = 0, qr = l-1;
            //std::cout<<ql<<' '<<qr<<std::endl;
            while(ql < qr){
                int qm = ql + qr + 1 >> 1;
                if (ask(qm, r) == find) qr = qm-1;
                else ql = qm;
            }
            for(int i=ql+1;i<l;++i) need.push_back(i);
            //std::cout << ql+1 << ' ' << l << '\n';
            p[ql] = find;
            l = ql;
        } else {
            // To right
            int ql = r+1, qr = n-1;
            //std::cout<<ql<<' '<<qr<<std::endl;
            while(ql < qr){
                int qm = ql + qr >> 1;
                if (ask(l, qm) >= find+1) qr = qm;
                else ql = qm + 1;
            }
            for(int i=r+1;i<ql;++i) need.push_back(i);
            //std::cout << r+1 << ' ' << ql << '\n';
            p[ql] = find;
            r = ql;
        }
        // Upd
        int to_find = ask(l, r);
        for(int i=find+1;i<to_find;++i){
            //std::cout << "init" << i<< "\n";
            int bk = need.back();
            need.pop_back();
            p[bk] = i;
        }
        find = to_find;
        //std::cout<<l<<' '<<r<<'\n';
    }
    return p;
}