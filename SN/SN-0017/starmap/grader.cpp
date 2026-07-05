#include <bits/stdc++.h>
#include "starmap.h"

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
/*-------------------------------------------------------------*/
#include "starmap.h"
#include<bits/stdc++.h>
#define vc vector
#define vci vector<int>
#define pb push_back
using namespace std;
const int N=505;
bool e[N][N];
int kkksc03;
void init(int c, int t){kkksc03=c;return;}
void make_round_3(vc<int>a){//cout<<"round(";for(int x:a)cout<<x<<" ";cout<<")\n";
	for(int i=1;i+1<a.size();i++){
		vc<int>b;
		b.pb(a[0]);b.pb(a[i]);b.pb(a[i+1]);
		invert(b);
	}
}
void dfs_round(int n){
	bool ee[N][N];
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)ee[i][j]=e[i][j];
	
	int st[N],cnt=0;
	int head[N],tot=1;
	int next[N*N],to[N*N];
	for(int i=1;i<=n;i++)head[i]=0;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(!e[i][j]){//cout<<"("<<i<<","<<j<<")\n";
				next[++tot]=head[i];head[i]=tot;to[tot]=j;
				swap(i,j);
				next[++tot]=head[i];head[i]=tot;to[tot]=j;
				swap(i,j);
			}
		}
	}
	bool v[N];
	for(int i=1;i<=n;i++)v[i]=0;
	for(int s=1;s<=n;s++){//cout<<"start="<<s<<"\n";
		st[++cnt]=s;v[s]=1;
		while(cnt){//for(int i=1;i<=cnt;i++)cout<<st[i]<<" ";cout<<"\n";
			int x=st[cnt];
			int i=head[x];
			if(!i){//cout<<"die("<<x<<")\n";
				v[x]=0;
				cnt--;continue;
			}
			int y=to[i];
			i=next[i];
			head[x]=i;
			if(e[x][y]||ee[x][y])continue;
			ee[x][y]=ee[y][x]=1;
			if(!v[y]){//cout<<x<<"-->ins("<<y<<")\n";
				st[++cnt]=y;v[y]=1;
			}
			else{
				int z=cnt;
				while(st[z]!=y)z--;
				vci r;
				for(int i=z;i<=cnt;i++)r.pb(st[i]);
				for(int i=z;i<cnt;i++)e[st[i]][st[i+1]]=e[st[i+1]][st[i]]=1;
				e[x][y]=e[y][x]=1;
				while(cnt>z){
					v[st[cnt--]]=0;
				}
				make_round_3(r);
			}
		}
	}int m=0;
	for(int i=1;i<=n;i++)head[i]=0;tot=1;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(!e[i][j]){//cout<<"("<<i<<","<<j<<")\n";
				next[++tot]=head[i];head[i]=tot;to[tot]=j;
				swap(i,j);
				next[++tot]=head[i];head[i]=tot;to[tot]=j;
				swap(i,j);m++;
			}
		}
	}
	int d[N];
	for(int i=1;i<=n;i++){
		d[i]=0;
		for(int j=1;j<=n;j++)if(i!=j&&!e[i][j])d[i]+=1;
	}
//	cout<<n<<" "<<m<<" ";
//	int r = n*(n-1)/2;
//  for (int i = 0; i < n; i++)r -= grader::B[i].count();
//	cout<<r<<" ";
//	r=0;
//	for(int i=1;i<=n;i++)r+=(d[i]&1);
//	cout<<r<<"\n";
	queue<int>q;
	for(int i=1;i<=n;i++)if(d[i]==1){q.push(i);}
	for(int i=1;i<=n;i++)v[i]=(d[i]&1);
	while(q.size()){
		int s=q.front();q.pop();
		cnt=0;
		int x=s;
		st[++cnt]=s;
		while(x==s||!v[x]){
			int i=head[x];
			if(!i)break;
			int y=to[i];i=next[i];head[x]=i;
			if(e[x][y])continue;
			st[++cnt]=y;
			e[x][y]=e[y][x]=1;
			d[x]--;d[y]--;v[x]=0;v[y]=0;
			x=y;
		}
		if(d[x]==1)q.push(x);
		if(cnt>2){
			vci b;
			for(int i=1;i<=cnt;i++)b.pb(st[i]);
			make_round_3(b);
		}
	}
	
	m=0;
	for(int i=1;i<=n;i++)head[i]=0;tot=1;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(!e[i][j]){//cout<<"("<<i<<","<<j<<")\n";
				next[++tot]=head[i];head[i]=tot;to[tot]=j;
				swap(i,j);
				next[++tot]=head[i];head[i]=tot;to[tot]=j;
				swap(i,j);m++;
			}
		}
	}for(int i=1;i<=n;i++)if(d[i]==1){q.push(i);}
	for(int i=1;i<=n;i++)v[i]=(d[i]&1);
	while(q.size()){
		int s=q.front();q.pop();
		cnt=0;
		int x=s;
		st[++cnt]=s;
		while(x==s||!v[x]){
			int i=head[x];
			if(!i)break;
			int y=to[i];i=next[i];head[x]=i;
			if(e[x][y])continue;
			st[++cnt]=y;
			e[x][y]=e[y][x]=1;
			d[x]--;d[y]--;v[x]=0;v[y]=0;
			x=y;
		}
		if(d[x]==1)q.push(x);
		if(cnt>2){
			vci b;
			for(int i=1;i<=cnt;i++)b.pb(st[i]);
			make_round_3(b);
		}
	}
	
	m=0;
	for(int i=1;i<=n;i++)head[i]=0;tot=1;
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(!e[i][j]){//cout<<"("<<i<<","<<j<<")\n";
				next[++tot]=head[i];head[i]=tot;to[tot]=j;
				swap(i,j);
				next[++tot]=head[i];head[i]=tot;to[tot]=j;
				swap(i,j);m++;
			}
		}
	}for(int i=1;i<=n;i++)if(d[i]==1){q.push(i);}
	for(int i=1;i<=n;i++)v[i]=(d[i]&1);
	while(q.size()){
		int s=q.front();q.pop();
		cnt=0;
		int x=s;
		st[++cnt]=s;
		while(x==s||!v[x]){
			int i=head[x];
			if(!i)break;
			int y=to[i];i=next[i];head[x]=i;
			if(e[x][y])continue;
			st[++cnt]=y;
			e[x][y]=e[y][x]=1;
			d[x]--;d[y]--;v[x]=0;v[y]=0;
			x=y;
		}
		if(d[x]==1)q.push(x);
		if(cnt>2){
			vci b;
			for(int i=1;i<=cnt;i++)b.pb(st[i]);
			make_round_3(b);
		}
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)e[i][j]=0;
	for(int i=0;i<m;i++){e[u[i]][v[i]]=e[v[i]][u[i]]=1;}
	if(k==3){
		vector<int>deg(n+5);
		for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j)deg[i]+=1-e[i][j];
		int ans=n*(n-1)/2;
		int num=0;
		for(int i=1;i<=n;i++)num+=(deg[i]&1);
		ans-=num/2;
		report(ans);
		dfs_round(n);
	}
}
/*-------------------------------------------------------------*/
signed main() {
	freopen("starmap4.in","r",stdin);
//	freopen("starmap.out","w",stdout);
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
}
/*
0 1 50 0 3 11451419

0 1
6 5 3 1145
1 3
1 4
1 6
2 4
3 5
*/
