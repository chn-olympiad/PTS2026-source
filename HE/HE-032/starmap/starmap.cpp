#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;





//namespace grader {
//    int n, k, p, m, c;
//    struct Bitset {
//        std::vector<uint64_t> b;
//        Bitset(int n) {b.resize((n + 63) >> 6);}
//        void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
//        void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
//        int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
//        void operator^=(const Bitset &B) {
//            for (size_t i = 0; i < b.size(); i++)
//                b[i] ^= B.b[i];
//        }
//        int count() {
//            int r = 0;
//            for (size_t i = 0; i < b.size(); i++)
//                r += __builtin_popcountll(b[i]);
//            return r;
//        }
//    };
//    std::vector<Bitset> B;
//    void ensure(bool expr) {
//        if (!expr) {
//            std::cout << "Invalid operation." << std::endl;
//            exit(0);
//        }
//    }
//    void init() {
//        m = 0;
//        c = -1;
//        B.assign(n, n);
//    }
//    void add(int u, int v) {
//        B[--u].set(--v);
//    }
//    void report(int c) {
//        ensure(grader::c == -1);
//        ensure(0 <= c and c <= n * (n - 1) / 2);
//        grader::c = c;
//    }
//    void invert(const std::vector<int> &s) {
////    	cout<<"invert:";for(auto it:s)cout<<it<<' ';cout<<'\n';
//        ensure(c != -1);
//        ensure(static_cast<int>(s.size()) == k);
//        ensure(m < p);
//        m++;
//        Bitset F(n);
//        for (int i = 0; i < k; i++) {
//            ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
//            F.set(s[i] - 1);
//        }
//        for (int i = 0; i < n; i++)
//            if (F.ask(i)) {
//                F.reset(i);
//                B[i] ^= F;
//            }
//    }
//    void output() {
//        int r = 0;
//        for (int i = 0; i < n; i++)
//            r += B[i].count();
//        std::cout << c << ' ' << (r == c) << std::endl;
//    }
//}
//void report(int c) {
//    grader::report(c);
//}
//void invert(std::vector<int> s) {
//    grader::invert(s);
//}





void init(int c, int t) {
	return;
}
#define pcnt __builtin_popcount
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	vector<unsigned int>e(33);
	int pr=0,ans=0,f=0;vector<int>ins(0);
	for(int i=0;i<m;++i)--u[i],--v[i],e[u[i]]|=1u<<v[i],e[v[i]]|=1u<<u[i];
	for(int i=0;i<n;++i)ans+=pcnt(e[i]);
	while(1){
		f=0;
		for(unsigned int i=0;i<(1u<<n);++i){
			if(pcnt(i)!=k)continue;
			pr=ans;
			for(int j=0;j<n;++j)if((i>>j)&1)ans-=pcnt(e[j]),e[j]^=i^(1u<<j),ans+=pcnt(e[j]);
			if(pr<ans){
				f=1;ins.emplace_back(i);
			}else{
				ans=pr;
				for(int j=0;j<n;++j)if((i>>j)&1)e[j]^=i;
			}
		}
		if(!f)break;
	}
	report(ans>>1);
	
	for(auto i:ins){
		vector<int>v(0);
		for(int j=0;j<n;++j)if((i>>j)&1)v.emplace_back(j+1);
//		cerr<<'\n';
		invert(v);
	}
}
//int main()
//{
//	freopen("starmap3.in","r",stdin);
//	int c, t;
//    std::cin >> c >> t;
//    init(c, t);
//    for (int i = 1; i <= t; i++) {
//        int n, m, k, p;
//        std::cin >> n >> m >> k >> p;
//        grader::n = n;
//        grader::k = k;
//        grader::p = p;
//        std::vector<int> u(m), v(m);
//        grader::init();
//        for (int j = 0; j < m; j++)
//            std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
//        starmap(n, m, k, p, u, v);
//        grader::output();
//    }
//	return 0;
//}
/*

*/
