#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#include "starmap.h"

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
//        //cerr<<c<<" "<<r<<endl;
//        std::cout << c << ' ' << (r == c) << std::endl;
//    }
//}
//void report(int c) {
//    grader::report(c);
//}
//void invert(std::vector<int> s) {
//    grader::invert(s);
//}

const int N=5e2+10,M=2e5+10;
int Id;
int n,m,K,p;
int U[M],V[M],d[N],E[N][N],A[N];
int Ans,aans;

void init(int c,int t) { Id=c; return ; }

void Solve(){
	for(int i=1;i<=n;i++) d[i]=0;
	for(int i=1;i<=m;i++){
		int u=U[i],v=V[i];
		d[u]++; d[v]++;
	}
	int op=(K-1)&1,num=(n-1)&1;
	int ans=0,cnt=0;
	for(int i=1;i<=n;i++){
		int q=(d[i]&1);
		if(q==num) ans+=n-1;
		else ans+=n-1-1,cnt++;
	}
	int qwq=K*(K-1)/2;
	//cout<<ans/2<<" "<<m<<" "<<cnt<<" "<<K*(K-1)/2<<endl;
	if(op){
		ans=n*(n-1)/2;
		if(qwq%2==0 && ((ans&1)^(m&1))) report(ans-1),aans=ans-1;
		else report(ans),aans=ans;
		return ;
	}
	if(!cnt) report(ans/2-3),aans=ans/2-3;
	else {
		ans/=2;
		if(qwq%2==0 && ((ans&1)^(m&1))) report(ans-1),aans=ans-1;
		else report(ans),aans=ans;
	}
}

void S1(){
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) E[i][j]=0;
	}
	for(int i=1;i<=m;i++){
		int u=U[i],v=V[i];
		E[u][v]=E[v][u]=1;
	}
	vector<int>s;
	while(1){
		int F=0;
		for(int i=1;i<=n;i++){
			if(n-1-d[i]>=2) { F=i; break; }
		}
		if(!F) break;
		int A=0,B=0;
		for(int i=1;i<=n;i++){
			if(i==F || E[i][F]) continue;
			if(!A) A=i;
			else { B=i; break; }
		}
		s.clear();
		s.pb(F); s.pb(A); s.pb(B);
		invert(s);
		d[F]+=2; d[A]++; d[B]++;
		if(E[A][B]) d[A]--,d[B]--;
		else d[A]++,d[B]++;
		E[F][A]^=1; E[A][F]^=1;
		E[F][B]^=1; E[B][F]^=1;
		E[B][A]^=1; E[A][B]^=1;
	}
//	for(int i=1;i<=n;i++) cerr<<d[i]<<" ";
//	cerr<<endl;
}

int Get(){
	int sum=0;
	for(int i=1;i<=K;i++){
		for(int j=i+1;j<=K;j++){
			if(E[A[i]][A[j]]) sum--;
			else sum++;
		}
	}
	return sum;
}

void Change(){
	for(int i=1;i<=K;i++){
		for(int j=i+1;j<=K;j++){
			E[A[i]][A[j]]^=1; E[A[j]][A[i]]^=1;
		}
	}
}

mt19937 rnd(time(0)) ;

void S2(){
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++) E[i][j]=0;
	}
	for(int i=1;i<=m;i++){
		int u=U[i],v=V[i];
		E[u][v]=E[v][u]=1;
	}
	Ans=m;
	int qwq=0; 
	while(Ans<aans && qwq<=10000){
		qwq++;
		for(int i=1;i<=n;i++) A[i]=i;
		shuffle(A+1,A+1+n,rnd);
		int val=Get();
		if(val>0){
			vector<int>s; s.clear();
			for(int i=1;i<=K;i++) s.pb(A[i]);
			invert(s);
			Ans+=val;
			Change();
		}
	}
}

void starmap(int nn,int mm,int kk,int pp,vector<int>uu,vector<int>vv){
	n=nn,m=mm,K=kk,p=pp;
	for(int i=0;i<m;i++) U[i+1]=uu[i],V[i+1]=vv[i];
	Solve();
	if(Id>=5 && Id<=7) { S1(); return ; }
	else if(Id && Id<=4) S2();
}

//signed main() {
////	freopen("in.in","r",stdin);
////	freopen("1.out","w",stdout);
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
//    return 0;
//}
