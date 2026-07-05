#include <bits/stdc++.h>
#include "perm1.h"
#define maxn 100005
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
int a[maxn],b[maxn];
signed main() {
    freopen("perm2.in","r",stdin);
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
        //puts("qwq");
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
                std::cout << "Wrong answer." << std::endl;
                return 0;
            }
            f[q[j]] = 1;
        }
        //puts("qwq");
        //for(int i = 0;i<n;++i)std::cout<<q[i]<<' ',a[q[i]] = i;putchar('\n');
        //for(int i = 0;i<n;++i)printf("%d ",a[i]);putchar('\n');
        //for(int i = 0;i<n;++i)b[p[i]] = i;putchar('\n');
        //for(int i = 0;i<n;++i)printf("%d ",b[i]);putchar('\n');
        for(int i = 1,l = b[0],r = b[0];i<n;++i)
        {
            //if(a[i]<l||a[i]>r)printf("%d %d\n",a[i],b[i]);
            l = std::min(l,b[i]),r = std::max(r,b[i]);
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    printf("%d %d&&&&\n",l,r);
                    std::cout << "Wrong answer." << std::endl;
                    return 0;
                }
            }
        m = std::max(m, grader::m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
