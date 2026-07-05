#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
constexpr int N=505;
void init(int c, int t)
{
    return;
}
int c[N],f[N];
bool is[N][N],d[N];
void op(const int x,const int y,const int z)
{
	is[x][y]^=1,is[y][x]^=1,is[y][z]^=1,is[z][y]^=1,is[x][z]^=1,is[z][x]^=1;
	invert({x,y,z});
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
	fill(c+1,c+1+n,0),fill(d+1,d+1+n,n&1),memset(is,0,sizeof is);
	int ans=0;
    for(int i=0;i<m;++i)
		is[u[i]][v[i]]=is[v[i]][u[i]]=1,++c[u[i]],++c[v[i]],d[u[i]]^=1,d[v[i]]^=1;
	if(k==3)
	{
		int x,g=k+1>>1;
		for(int i=1;i<=n;++i)
		{
			x=n-1-c[i];
			if(x<g)
				ans+=n-1-x;
			else
			{
				if(k&1)
				{
					while(x>=g)
						x-=2;
				}
				else
					x=g-1;
				ans+=n-1-x;
			}
		}
		report(ans>>1);
		/*for(int i=1;i<n;++i)
		{
			int pre=0;
			for(int j=i+1;j<=n;++j)
				if(!d[j]&&!is[i][j])
				{
					if(!pre)
						pre=j;
					else
						op(i,pre,j),pre=0;
				}
			for(int j=i+1;j<=n;++j)
				if(!is[i][j]&&d[j])
				{
					if(!pre)
						pre=j;
					else
						op(i,pre,j),pre=0;
				}
			if(pre&&!d[pre])
			{
				for(int j=i+1;j<=n;++j)
					if(is[i][j]&&d[j])
					{
						op(i,pre,j);
						break;
					}
			}
			for(int j=i+1;j<=n;++j)
				if(!is[i][j])
					d[j]^=1;
		}*/
		return;
	}
	
	memset(f,0,sizeof f);
	for(int i=0;i<=n-1;++i)
		f[i]=i;
	for(int t=0;t<=n+3;++t)
	{
		for(int i=0;i<n;++i)
			for(int j=0;j<=i&&j<k;++j)
				if(n-1-i>=k-1-j)
					f[i]=max(f[i],f[i-j+(k-1-j)]);//,cerr<<i<<"->"<<i-j<<'\n';
	}
	
//	cerr<<n<<'\n';
	for(int i=1;i<=n;++i)
		ans+=f[c[i]];
	report(ans>>1);
}

/*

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
    void output() {
        int r = 0;
        for (int i = 0; i < n; i++)
            r += B[i].count();
        std::cout << c << ' ' << (r == c) << std::endl;
    }
}
void report(int c) {
    grader::report(c);
}
void invert(std::vector<int> s) {
    grader::invert(s);
}

signed main() {
	freopen("starmap4.in","r",stdin);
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
    return 0;
}*/
