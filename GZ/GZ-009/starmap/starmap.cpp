//GZ-009 贵阳市第一中学 甘梓辰
#include<bits/stdc++.h>
#include "starmap.h"
#define int long long
using namespace std;
int C,t;
void init(int c,int t){
	C=c;
	srand(time(0));
	return ; 
}
void report(int c);
void invert(std::vector<int> s);
int e[505][505],to[505],vis[500005];
vector<int> ans[2000005];
int calc(int x){
	int n=ans[x].size(),cnt=0;
	for(int i=0;i<n;i++){
		for(int j=i+1;j<n;j++){
			cnt-=e[ans[x][i]][ans[x][j]];
			e[ans[x][i]][ans[x][j]]^=1;
			cnt+=e[ans[x][i]][ans[x][j]];
		}
	}
	return cnt;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	for(int i=0;i<m;i++){
		e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	}
	int cnt=0;
	if(k==3){
		for(int i=1;i<=n;i++){
			int lst=0,op=0;
			for(int j=i+1;j<=n;j++){
				if(!e[i][j]){
					if(op){
						ans[++cnt].clear();
						ans[cnt].push_back(i);
						ans[cnt].push_back(lst);
						ans[cnt].push_back(j);
						op=0;
						e[i][lst]=1;
						e[i][j]=1;
						e[lst][j]^=1;
					}else{
						lst=j;
						op=1;
					}
				}
			}
		}
		if(e[n-2][n-1]+e[n-2][n]+e[n-1][n]<2){
			ans[++cnt].clear();
			ans[cnt].push_back(n-2);
			ans[cnt].push_back(n-1);
			ans[cnt].push_back(n);
			e[n-2][n-1]^=1;
			e[n-2][n]^=1;
			e[n-1][n]^=1;
		}
		int k=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				k+=e[i][j];
				e[i][j]=e[j][i]=0;
			}
		}
//		cout<<k<<endl;
		report(k);
		for(int i=1;i<=cnt;i++){
			invert(ans[i]);
		}
		return ;
	}else if(n<=18){
		int K=(5000000/(2*(n*n)/8))/20;
		for(int i=0;i<(1<<n);i++){
			int x=0;
			for(int j=0;j<n;j++){
				if((1<<j)&i){
					x++;
				}
			}
//			cout<<x<<endl;
			if(x==k){
				ans[cnt].clear();
				for(int j=0;j<n;j++){
					if((1<<j)&i){
						ans[cnt].push_back(j+1);
					}
				}
				cnt++;
			}
		}
		vector<int> anss;
		int mx=0; 
		for(int _=0;_<=K;_++){
			int x=0,sum=m;
			vector<int> p;
			while(x<min(cnt,20ll)){
				int y=rand()%cnt;
				if(!vis[y]){
					vis[y]=1;
					p.push_back(y);
					x++;
					sum+=calc(y);
//					cout<<y<<" ";
				}
			}
//			cout<<endl;
			for(int i=0;i<min(cnt,20ll);i++){
				calc(p[i]);
				vis[p[i]]=0;
			}
			if(sum>mx){
				mx=sum;
				anss=p;
			}
			p.clear();
		}
		for(int _=0;_<=K;_++){
			int x=0,sum=m;
			vector<int> p;
			while(x<min(cnt,19ll)){
				int y=rand()%cnt;
				if(!vis[y]){
					vis[y]=1;
					p.push_back(y);
					x++;
					sum+=calc(y);
//					cout<<y<<" ";
				}
			}
//			cout<<endl;
			for(int i=0;i<min(cnt,19ll);i++){
				calc(p[i]);
				vis[p[i]]=0;
			}
			if(sum>mx){
				mx=sum;
				anss=p;
			}
			p.clear();
		}
		report(mx);
		for(int i=0;i<anss.size();i++){
			invert(ans[anss[i]]);
		}
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				e[i][j]=e[j][i]=0;
			}
		}
	}
	
}
//namespace grader {
//    int n, k, p, m, c;
//    struct Bitset {
//        std::vector<unsigned long long> b;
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
//signed main(){
//	freopen("starmap.in","r",stdin);
//	freopen("starmap.out","w",stdout);
//    int c, t;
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
//void report(int c) {
//    grader::report(c);
//}
//void invert(std::vector<int> s) {
//    grader::invert(s);
//}


