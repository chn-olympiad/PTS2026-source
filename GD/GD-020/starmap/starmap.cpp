#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;bool Mbe;
namespace MAOJUN{

const int N=505;
int n,m,k,p,a[N][N],b[N][N],d[N];

inline void flip(int u,int v){b[u][v]^=1;b[v][u]^=1;}
int cnt;
inline bool op(vector<int>s){
	if(!cnt)return 0;cnt--;
	assert(s.size()==k);
	for(int i=0;i<k;i++)for(int j=0;j<i;j++)flip(s[i],s[j]);
	invert(s);
	return 1;
}
inline void slv(int _n,int _m,int _k,int _p,vector<int>u,vector<int>v){
	n=_n;m=_m;k=_k;p=_p;cnt=p;
	memset(a,0,sizeof a);memset(d,0,sizeof d);
	for(int i=0;i<m;i++)a[u[i]][v[i]]=a[v[i]][u[i]]=1;
	if(~k&1){
		for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)b[i][j]=i!=j;
		if(!(k*(k-1)/2&1)&&(m&1)!=(n*(n-1)/2&1))flip(1,2);
	}else{
		for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)b[i][j]=i!=j;
		int as=n*(n-1),ax=0,ay=0;
		for(int u=1,lt=0;u<=n;u++){
			for(int v=1;v<=n;v++)d[u]+=a[u][v];
			if((d[u]&1)!=(n-1&1)){
				if(lt){ax=u;ay=lt;flip(u,lt);lt=0;}
				else lt=u;as--;
			}
		}
		int t=as/2;
		if(!(k*(k-1)/2&1)&&(m&1)!=(t&1)){
			if(ax){
				int z=1;while(z==ax||z==ay)z++;
				flip(ax,ay);flip(ax,z);flip(ay,z);
			}else{
				flip(1,2);flip(2,3);flip(3,1);
			}
		}
	}
	int as=0;
	for(int i=1;i<=n;i++)for(int j=1;j<i;j++)as+=b[i][j];
	report(as);
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)b[i][j]^=a[i][j];
	if(k==3){
		for(int u=1;u<=n;u++)
			for(int v=1,lt=0;v<=n;v++)if(b[u][v])
				if(lt){op(vector<int>({u,v,lt}));lt=0;}
				else lt=v;
	}
}

}void init(int c,int t){}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	MAOJUN::slv(n,m,k,p,u,v);
}
#ifdef TM
namespace grader {
    int n, k, p, m, c;
    struct Bitset {
        std::vector<uint64_t> b;
        Bitset(int n) {b.resize((n + 63) >> 6);}
        void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
        void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
        int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
        void operator^=(const Bitset &B) {
            for (size_t i = 0; i < b.size(); i++)
                b[i] ^= B.b[i];
        }
        int count() {
            int r = 0;
            for (size_t i = 0; i < b.size(); i++)
                r += __builtin_popcountll(b[i]);
            return r;
        }
    };
    std::vector<Bitset> B;
    void ensure(bool expr) {
        if (!expr) {
            std::cout << "Invalid operation." << std::endl;
            exit(0);
        }
    }
    void init() {
        m = 0;
        c = -1;
        B.assign(n, n);
    }
    void add(int u, int v) {
        B[--u].set(--v);
    }
    void report(int c) {
        ensure(grader::c == -1);
        ensure(0 <= c and c <= n * (n - 1) / 2);
        grader::c = c;
    }
    void invert(const std::vector<int> &s) {
        ensure(c != -1);
        ensure(static_cast<int>(s.size()) == k);
        ensure(m < p);
        m++;
        Bitset F(n);
        for (int i = 0; i < k; i++) {
            ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
            F.set(s[i] - 1);
        }
        for (int i = 0; i < n; i++)
            if (F.ask(i)) {
                F.reset(i);
                B[i] ^= F;
            }
    }
    vector<int>as;
    void output() {
        int r = 0;
        for (int i = 0; i < n; i++)
            r += B[i].count();
        as.emplace_back(r==c);
        std::cout << c << ' ' << 1 << std::endl;
    }
    void judge(){
    	for(int i:as)fprintf(stderr,"%d",i);fprintf(stderr,"\n");
    }
}
void report(int c) {
    grader::report(c);
}
void invert(std::vector<int> s) {
    grader::invert(s);
}
bool Med;int main(){
#ifdef IO
	// freopen("B.in","r",stdin);
    freopen("B/starmap3.in","r",stdin);
    freopen(".out","w",stdout);
#endif
    atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
    
    int c, t;
    std::cin >> c >> t;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n, m, k, p;
        std::cin >> n >> m >> k >> p;
        grader::n = n;
        grader::k = k;
        grader::p = p;
        std::vector<int> u(m), v(m);
        grader::init();
        for (int j = 0; j < m; j++)
            std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
        starmap(n, m, k, p, u, v);
        grader::output();
    }
    grader::judge();
    return 0;
}
#endif