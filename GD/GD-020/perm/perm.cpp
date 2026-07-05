#include<bits/stdc++.h>
#include"perm.h"
using namespace std;bool Mbe;
namespace MAOJUN{

typedef vector<int> vct;
const int N=3e4+5;
int pr[N],sf[N],p[N];bool vs[N];

vct a[N];
inline vct slv(int n){
	int p0=n-1;pr[n-1]=0;
	for(int i=1;i<n;i++){
		pr[i-1]=query(i,n-1);
		if(!pr[i-1])for(p0=i-1;i<n;i++)pr[i]=0;
	}
	for(int i=0;i<=p0;i++)sf[i]=0;
	for(int i=p0+1;i<n;i++)sf[i]=query(0,i-1);
	memset(vs,0,n);memset(p,0xff,n<<2);
	for(int i=0;i<n;i++)if(!i||pr[i]!=pr[i-1])vs[p[i]=pr[i]]=1;
	for(int i=0;i<n;i++)if(i==n-1||sf[i]!=sf[i+1])vs[p[i]=sf[i]]=1;
	for(int i=0;i<n;i++)if(p[i]==-1)a[max(pr[i],sf[i])].emplace_back(i);
	for(int i=n-1,j=n-1;~i;i--){for(int k:a[i]){
		while(vs[j])j--;p[k]=j--;
#ifdef TM
		assert(j>=i);
#endif
	}a[i].clear();}
	return vct(p,p+n);
}

}void init(int c,int t){}
vector<int>perm(int n){return MAOJUN::slv(n);}
#ifdef TM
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
bool Med;int main(){
#ifdef IO
	freopen("A.in","r",stdin);
	freopen(".out","w",stdout);
#endif
	atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
	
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
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer." << std::endl;
                    return 1;
                }
            }
        assert(grader::m<=n);
        m = std::max(m, grader::m);
    }
    std::cout << "Correct.\n" << m << std::endl;
    return 0;
}
#endif