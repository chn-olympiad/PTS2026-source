#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
constexpr int N=50005;
int n,ans[N],it;
bitset<N>is;
void init(int c, int t)
{
    return;
}
void sett(const int x)
{
	n=x;
}
void upd(const int i,const int x)
{
	ans[i]=x,is[x]=1;
}
int getv()
{
	while(is[it])
		--it;
	return it;
}
void solve(const int l,const int r,const int d,int u=-1,int v=-1)
{
	if(l==r)
	{
		ans[l]=0;
		return;
	}
	if(u==-1)
		u=query(l+1,r);
	if(v==-1)
		v=query(l,r-1);
	if(u==d)
	{
		upd(l,getv());
		return solve(l+1,r,d,-1,v);
	}
	if(v==d)
	{
		upd(r,getv());
		return solve(l,r-1,d,u,-1);
	}
	if(u>v)
	{
		upd(l,u);
		return solve(l+1,r,u,-1,v);
	}
	else
	{
		upd(r,v);
		return solve(l,r-1,v,u,-1);
	}
}
std::vector<int> perm(int n)
{
    sett(n),memset(ans,-1,sizeof ans),it=n-1,is.reset();
	solve(0,n-1,n);
    vector<int>p;
    p.clear();
    for(int i=0;i<n;++i)
		p.push_back(ans[i]);
    return p;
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
	freopen("perm3.in","r",stdin);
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
*/
