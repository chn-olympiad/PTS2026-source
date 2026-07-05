#include <bits/stdc++.h>
#include "perm.h"

namespace scoring{
double f(int x){
    if(x<=100)
        return 1;
    if(x<=200)
        return 1-sqrt(x-100)/50;
    if(x<=4950)
        return 0.8-sqrt(x-200)/170;
    return 0;
}
double g(int x){
    if(x<=30000)
        return 1;
    if(x<=30015)
        return 1-(7.*(x-30000))/(5.*(5*x-149991));
    if(x<=60000)
        return 0.75-sqrt(x-30015)/700;
    return 0.5-sqrt(x-60000)/2500;
}
}

namespace grader {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation." << std::endl;
            exit(1);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}

signed main() {
    int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::n = n;
        grader::m = 0;
        grader::p = p;
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid operation. (|result| != n)" << std::endl;
            return 1;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 1;
            }
            f[q[j]] = 1;
        }
        for (int l = 0; l < n; l++){
            std::vector<int> s1(n);
            std::vector<int> s2(n);
            int resp=0,resq=0;
            for (int r = l; r < n; r++) {
                ++s1[p[r]];
                ++s2[q[r]];
                while(resp<n&&s1[resp])
                    ++resp;
                while(resq<n&&s2[resq])
                    ++resq;
                if (resp != resq) {
                    std::cout << "Wrong answer. [" <<l<<' '<<r<<"]" << std::endl;
                    return 1;
                }
            }
        }
        // for (int l = 0; l < n; l++)
        //     for (int r = l + 1; r < n; r++) {
        //         int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
        //         int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
        //         if (resp != resq) {
        //             std::cout << "Wrong answer. [" <<l<<' '<<r<<"]" << std::endl;
        //             return 1;
        //         }
        //     }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct. " << std::setw(5) << m << "  ";
    if(c<=3)
        std::cout<<"\033[32;1mAccepted\033[0m"<<std::endl;
    else if(c<=8)
        std::cout<<"\033[32;1mScoring\033[0m "<<scoring::f(m)<<" (F "<<c<<")"<<std::endl;
    else
        std::cout<<"\033[32;1mScoring\033[0m "<<scoring::g(m)<<" (G "<<c<<")"<<std::endl;
    return 0;
}
