#include<bits/stdc++.h>
#include"perm.h"
#define vi vector<int>
#define pii pair<int,int>
#define fir first
#define sec second
using namespace std;
const int N=2e5+10,INF=0x3f3f3f3f;
int ln,pr[N],sf[N],a[N],b[N],bk[N];
pii pb[N];
void init(int c,int t) {
//	freopen("perm2.in","r",stdin);
//	freopen("perm.out","w",stdout);
}
int cc(int l,int r) {return min(pr[l-1],sf[r+1]);}
vi perm(int n) {
	ln=0;
	for(int i=0;i<=n+1;i++) pr[i]=sf[i]=bk[i]=0,a[i]=n,b[i]=-1;
	pr[0]=sf[n+1]=n;
	int ps=n;
	for(int i=1;i<n;i++) {
		pr[i]=query(i,n-1);
		if(!pr[i]) {
			ps=i;
			break;
		}
	}
	for(int i=ps+1;i<=n;i++) sf[i]=query(0,i-2);
	for(int i=1;i<=n;i++) {
		if(pr[i]!=pr[i-1]) a[i]=pr[i];
		else b[i]=max(b[i],pr[i]);
//		printf("%d ",pr[i]);
	}
//	puts("");
	for(int i=n;i;i--) {
		if(sf[i]!=sf[i+1]) a[i]=sf[i];
		else b[i]=max(b[i],sf[i]);
//		printf("%d ",sf[i]);
	}
//	puts("");
	for(int i=1;i<=n;i++) {
		if(a[i]==n) pb[++ln]={b[i],i};
		else bk[a[i]]=1;
	}
	sort(pb+1,pb+1+ln,[&](pii x,pii y) {return x.fir>y.fir;});
	vi sq;
	for(int i=n-1;~i;i--) if(!bk[i]) sq.push_back(i);
	for(int i=1;i<=ln;i++) {
		int x=pb[i].fir,y=pb[i].sec;
//		printf("%d %d\n",x,y);
		a[y]=sq[i-1];
	}
	vi rs(n);
	for(int i=0;i<n;i++) {
		rs[i]=a[i+1];
//		printf("%d ",rs[i]);
	}
//	puts("");
	return rs;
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
mt19937_64 rnd(time(0));
signed main() {
    int c=0, t=1000, m = 0;
//    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n=50;
//        std::cin >> n;
        std::vector<int> p(n);
        for (int j = 0; j < n; j++) p[j]=j;
        shuffle(p.begin(),p.end(),rnd);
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
/*
简单题
duel过很类似的题
mex(l,r)=min(1~l-1,r+1~n)
问前后缀min即可 
问出0的位置，0前的后缀 和 0后的前缀min显然为0
问题转化为，给定前后缀min，找出一个合法排列
每个数等价于有一个限制，按限制从大到小排序贪心填 
不要爆零 不要爆零 不要爆零 不要爆零 不要爆零 不要爆零 

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

9:22过小数据的拍了 
*/
