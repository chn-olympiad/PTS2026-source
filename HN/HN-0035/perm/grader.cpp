#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
namespace grader {
    int n, m;
    std::vector<int> p;
    std::vector<int>qzmi,hzmi;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r){
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
        m++;
//        cout<<l<<" "<<r<<" "<<std::min((l?qzmi[l-1]:n),(r!=n-1?hzmi[r+1]:n))<<" "<<(l?qzmi[l-1]:n)<<" "<<(r!=n-1?hzmi[r+1]:n)<<endl;
        return std::min((l?qzmi[l-1]:n),(r!=n-1?hzmi[r+1]:n));
//        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}

signed main() {
    freopen("perm2.in","r",stdin);
    freopen("perm.out","w",stdout);
    int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::qzmi.clear();grader::hzmi.clear();
        for(int j=0;j<n;j++)grader::qzmi.push_back(p[j]);
        for(int j=0;j<n;j++)grader::hzmi.push_back(p[j]);
        for(int j=1;j<n;j++)grader::qzmi[j]=std::min(grader::qzmi[j],grader::qzmi[j-1]);
        for(int j=n-2;j>=0;j--)grader::hzmi[j]=std::min(grader::hzmi[j],grader::hzmi[j+1]);
//        cout<<grader::qzmi.size()<<" "<<grader::hzmi.size()<<"??\n";
//        continue;
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid operation." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
//            cout<<j<<' '<<q[j]<<" "<<f[q[j]]<<"!\n";
            cout<<q[j]<<" ";
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        cout<<"\n";
        if(n<=100){
            for (int l = 0; l < n; l++)
                for (int r = l + 1; r < n; r++) {
                    int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                    int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                    if (resp != resq) {
                        std::cout << "Wrong answer." << std::endl;
                        return 0;
                    }
                }
            m = std::max(m, grader::m);
        }else{
            m = std::max(m, grader::m);
        }
        
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
