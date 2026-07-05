#include <bits/stdc++.h>
#include "perm.h"
namespace grader
{
    int n,m;
    std::vector<int> p; 
    void init(int c, int t) 
    {
        return ; 
    }
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    std::vector<int> perm(int n) 
    {
        query(0, 3);
        query(3, 4);
        query(1, 5);
        query(3, 5);
        return std::vector<int>{4, 2, 5, 3, 0, 1};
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

int query (int l, int r) 
{
    return grader::query(l, r);
}
signed main()
{
   int c,t; 
   std::cin>>c>>t;
   init(c,t); 
   for (int ii=1;ii<=t;ii++)
   {
        int n;
        std::cin>>n;
        std::vector<int>p(n);
        for (int i=0;i<n;i++) std::cin>>p[i];
   }
   return 0;
}	