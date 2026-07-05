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
int kkksc03;
void init(int c,int t){kkksc03=c;}
std::vector<int> perm(int n){
	std::vector<int>l(n+5),r(n+5);
	for(int i=1;i<n;i++)l[i]=query(i+1-1,n-1);
	for(int i=2;i<=n;i++)r[i]=query(1-1,i-1-1);
	for(int i=1;i<=n;i++)l[i]++,r[i]++;
	l[0]=r[n+1]=n+1;
	l[n]=l[n+1]=r[1]=r[0]=1;
	int m=0;
	for(int i=1;i<=n;i++)if(l[i]==1){m=i;break;}
	std::vector<std::pair<int,int> >nd;//每个点至少要>什么
	std::vector<int>a(n+5);//已经确定的点
	a[m]=1;
	for(int i=1;i<m;i++)if(l[i]<l[i-1])a[i]=l[i];
	for(int i=m+1;i<=n;i++)if(r[i]<r[i+1])a[i]=r[i];
	std::vector<bool>v(n+5);
	for(int i=1;i<=n;i++)if(a[i])v[a[i]]=1;
	for(int i=1;i<=n;i++)if(!a[i])nd.push_back({std::max(l[i],r[i]),i});
	std::sort(nd.begin(),nd.end());
	int j=n;
	for(int i=(int)nd.size()-1;i>=0;i--){
		while(v[j])j--;
		v[j]=1;
		a[nd[i].second]=j;
	}
	std::vector<int>ret;
	for(int i=1;i<=n;i++)ret.push_back(a[i]-1);
	return ret;
}
signed main() {
	freopen("perm4.in","r",stdin);
//	freopen("perm.out","w",stdout);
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
