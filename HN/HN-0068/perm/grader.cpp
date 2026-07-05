#include <bits/stdc++.h>
#include "perm.h"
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
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}
int query (int l, int r) {
    return grader::query(l, r);
}
void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
    std::vector<int>p(n,-1);
    std::set<int> s,id;
    for (int i=0; i<n; i++) {
        s.insert(i);
        id.insert(i);
    }
    int l=0,r=n-1;
    while (l<r) {
        int mid=(l+r)>>1;
        //cout << l << " " << mid << " " << query(l,mid) << "\n";
        if (query(l,mid)>0) {
            r=mid;
        } else {
            l=mid+1;
        }
    }
    //cout << l << "\n";
    p[l]=0,s.erase(0),id.erase(l);
    for (int i=1; i<n && (l!=0 || r!=n-1); ) {
        int ql,qr;

        if (query(l,n-1)==i) {
            ql=0,qr=l-1;
            while (ql<qr) {
                int mid=(ql+qr+1)>>1;
                //cout << mid << " " << r << " " << query(mid,r)  <<"\n";
                if (query(mid,r)==i) {
                    qr=mid-1;
                } else {
                    ql=mid;
                }
            }
            p[ql]=i,s.erase(i),id.erase(ql);
            int o=query(ql,r);
            for (int k=i+1; k<o && id.size(); k++) {
                auto it=id.upper_bound(ql);
                if (it!=id.end() && *it<r) {
                        if (p[*it]!=-1) {
                        //cout << *it << " " << "Yes\n";
                    }
                    p[*it]=k,s.erase(k);
                    //cout << *it << " ";
                    id.erase(it);
                } else {
                    break;
                }
            }
            //cout << "\n";
            l=ql;
            i=o;
        } else {
            ql=r+1,qr=n-1;
            while (ql<qr) {
                int mid=(ql+qr)>>1;
                //cout << l << " " << mid << " " << query(l,mid)<< "\n";
                if (query(l,mid)==i) {
                    ql=mid+1;
                } else {
                    qr=mid;
                }
            }
            p[ql]=i,s.erase(i),id.erase(ql);
            int o=query(l,ql);
            for (int k=i+1; k<o && id.size(); k++) {
                auto it=id.upper_bound(l);
                if (it!=id.end() && *it<ql) {
                    p[*it]=k,s.erase(k);
                    //cout << *it << " ";
                    id.erase(it);
                } else {
                    break;
                }
            }
            r=ql;
            i=o;
        }
    }
    for (int i=0; i<n; i++) {
        if (p[i]==-1) {
            p[i]=*s.begin();
            s.erase(s.begin());
        }
        //cout << p[i] << " ";
    }
    //cout << "\n";
    return p;
}

signed main() {

    //("B.out","r",stdin);
    //freopen("perm.out","w",stdout);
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
            std::cout << "Invalid operation." << std::endl;
            return 0;
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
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
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
