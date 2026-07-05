#include "perm.h"
#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std; bool MEM;
using ll=long long; using ld=long double;
using pii=pair<int,int>; using pll=pair<ll,ll>;
const int I=1e9,N=3e4+7;
const ll J=1e18;
void www() {
//	freopen("perm3.in","r",stdin);
//	freopen("perm.out","w",stdout);
}
void init(int c,int t) {
    return;
}
int pf[N],pb[N],a[N];
int que(int l,int r) { return query(l-1,r-1); }
vector<int> perm(int n) { 
	pf[0]=n,pb[n+1]=n;
	for (int i=1;i<=n;i++) pf[i]=pb[i]=0;
	int p0=n;
	for (int i=1;i<n;i++) {
		int w=que(i+1,n);
		pf[i]=w;
		if (w==0) { p0=i; break; }
	}
	for (int i=n;i>p0;i--) {
		int w=que(1,i-1);
		pb[i]=w;
	}
	vector<pii> v;
	for (int i=1;i<=n;i++) if (pf[i]<pf[i-1]) v.pb({pf[i],i});
	for (int i=n;i;i--) if (pb[i]<pb[i+1]) v.pb({pb[i],i});
//	cerr<<" "<<v.size()<<"\n";
	sort(v.begin(),v.end()),v.pb({n,0});
	int l=p0,r=p0; set<int> s;
	for (int i=1;i<=n;i++) s.insert(i);
	for (int i=1;i<v.size();i++) {
		a[v[i].se]=v[i].fi,s.erase(v[i].se);
		l=min(l,v[i].se),r=max(r,v[i].se);
//		cerr<<i<<" "<<l<<" "<<r<<"\n";
		for (int j=v[i].fi+1;j<v[i+1].fi;j++) {
//			if (s.empty()) cerr<<j<<"\n";
			auto it=s.lower_bound(l);
			a[*it]=j,s.erase(it);
		}
	}
	vector<int> ans;
	for (int i=1;i<=n;i++) ans.pb(a[i]);
	return ans;
}
/*
mt19937 dnr(time(0));
int rnd(int l,int r) { return dnr()%(r-l+1)+l; }
int b[N],bf[N],bb[N];
int query(int l,int r) { return min(bf[l-1+1],bb[r+1+1]); }
int main() {
	for (int i=1;i<=10;i++) {
		cerr<<i<<"\n";
		int n=30000;
		cerr<<i<<"\n";
		iota(b+1,b+n+1,0),shuffle(b+1,b+n+1,mt19937(dnr()));
		cerr<<i<<"\n";
		bf[0]=n,bb[n+1]=n;
		cerr<<i<<"\n";
		for (int j=1;j<=n;j++) bf[j]=min(bf[j-1],b[j]);
		cerr<<i<<"\n";
		for (int j=n;j;j--) bb[j]=min(bb[j+1],b[j]);
		cerr<<i<<"\n";
		cerr<<"114514\n";
		perm(n);
		cerr<<"1919810\n";
		cerr<<i<<"\n";
	}
}
*/
/*
交互？？？？？？？？
询问区间 mex，确定整个序列的其中一种解
n<=3e4,2s

#1~3 怎么根据 n^2 对信息确定一种解？
0 的位置可以确定，然后找到最小的 mex>=2 的区间可以找到 1
然后可以确定 2 在不在这中间，不在的话可以确定，在就不知道怎么找了。
如果在的话好像可以随意确定。因为这个时候已经没有办法能区分区间内的数了。ok 15 
如果对于一个 i，区间里没有包含 0~i-1 的所有数，那么这个询问对于确定 i 没有任何意义
或者可以考虑排列上 mex 的另一种刻画：补集的 min。
这样实际上我们可以把操作数精简到 2n-1 就可以获得全部的区间信息
然后用同样的方法可以在 #4~8 拿 80% 的分数 ok 20
考虑如何精细实现在 #9~20 拿 50% 的分数
是不是直接实现就行了。ok 30

接下来就要把操作数往 n 进军了。应该不是很难，毕竟我们确实多问了很多东西。
好像很容易做到。在某一侧问到 0 的时候直接换边即可。
过了？ 

可能多少有点问题，但是是不错的开局。 
*/
/*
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

signed main() {
	www();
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
//        cerr<<grader::m<<"\n";
        m = std::max(m, grader::m);
        assert(grader::m<=grader::n);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
*/
