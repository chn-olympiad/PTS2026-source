#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    vector<int> a(n);
    int ans[30010],flag[30010],r=n-1,mx,ret,cnt=n-1,fl=1,fr=n;
    for(int i=0;i<=n+1;i++)flag[i]=0,ans[i]=-1;
    mx=n;
    while(r)
    {
        ret=query(0,r-1);
        if(ret<mx)
            ans[r+1]=ret,flag[ret]=1,mx=ret;
        if(ret==0)break;
        --r;
    }
    mx=n;
    for(int i=1;i<=r;i++)
    {
        ret=query(i,n-1);
        if(ret<mx)ans[i]=ret,flag[ret]=1,mx=ret;
    }
    while(fl<=fr)
    {
        while(cnt>=0 && flag[cnt])--cnt;
        if(cnt<0)break;
        while(ans[fl]!=-1)++fl;
        while(ans[fr]!=-1)--fr;
        if(ans[fl-1]>ans[fr+1])
            ans[fl]=cnt,flag[cnt]=1;
        else
            ans[fr]=cnt,flag[cnt]=1;
    }
    for(int i=1;i<=n;i++)
        a[i-1]=ans[i];
    return a;
}
/*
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

signed main() {
    int c, t, m = 0;
    std::cin >> c >> t;
    init(c, t);
    srand(time(0));
    int n;
    n=70;
    std::vector<int> p(n);
    for(int j=0;j<n;j++)p[j]=j;
    for (int i = 1; i <= t; i++) {
        for(int j=0;j<70;j++)swap(p[rand()%n],p[(rand()+2)%n]);
        /*std::cin >> n;
        for (int j = 0; j < n; j++) std::cin >> p[j];/*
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
}*/
