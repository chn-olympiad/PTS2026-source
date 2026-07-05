//#define zjh "string"
#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define ll long long
#define RCL(a,b,c,d) memset(a,b,sizeof(c)*(d))
#define tomin(a,...) ((a)=min({(a),__VA_ARGS__}))
#define tomax(a,...) ((a)=max({(a),__VA_ARGS__}))
#define FOR(i,a,b) for(int i(a); i<=(int)(b); ++i)
#define DOR(i,a,b) for(int i(a); i>=(int)(b); --i)
#define EDGE(g,i,x,y) for(int i(g.h[x]),y(g[i].v); ~i; y=g[i=g[i].nxt].v)
using namespace std;
constexpr int N(1e3+10),M(3e3+10);

struct Ecat {
#define DE(...) E(#__VA_ARGS__,__VA_ARGS__)
	template<class T>void operator ()(const char *fmt,T a) { cerr<<fmt<<':'<<a<<".\n"; }

	template<class T,class...Types>void operator ()(const char *fmt,T a,Types...args) {
		while(*fmt^',')cerr<<*fmt++;
		return cerr<<':'<<a<<", ",(*this)(++fmt,args...);
	}
} E;

namespace Modular {
	constexpr int B(131),P(998'244'353);

	int add(int a,int b) { return a+b>=P?a+b-P:a+b; }
	int sub(int a,int b) { return a-b<0?a-b+P:a-b; }
	int mul(int a,int b) { return (ll)a*b%P; }
	int &toadd(int &a,int b) { return a=add(a,b); }
	int &tosub(int &a,int b) { return a=sub(a,b); }
	int &tomul(int &a,int b) { return a=mul(a,b); }
} using namespace Modular;

namespace Hashs {
	int pw[N];

	void Init(const int n=N-5) {
		pw[0]=1;
		FOR(i,1,n)pw[i]=mul(pw[i-1],B);
	}

	void Hash(int n,char *S,int *h) {
		h[0]=0;
		FOR(i,1,n)h[i]=add(mul(h[i-1],B),S[i]);
	}

	int Q(int *h,int l,int r) { return sub(h[r],mul(h[l-1],pw[r-l+1])); }
} using namespace Hashs;

char S[N];
int ID,Cas,n,K;
int hS[N];

bool check(int m,char *T,int *hT) {
	FOR(l,1,m-n+1)if(Q(hT,l,l+n-1)==Q(hS,1,n))return true;
	return false;
}

int Test(int m,char *T,int *hT) {
	int sum(0);

	FOR(i,1,m) {
		int res(0);
		for(int l(1),r(min(n,m-i+1)),mid((l+r)>>1); l<=r; mid=(l+r)>>1)
			Q(hS,1,mid)==Q(hT,i,i+mid-1)?res=mid,l=mid+1:r=mid-1;
		++res;

		if(res>min(n,m-i+1))sum+=min(n-1,m-i+1);
		else {
			if(S[res]<T[i+res-1])sum+=res-1;
			else sum+=m-i+1;
		}
	}
	return sum;
}

namespace Sub1 {
	bool Check() {
		if(1<=ID&&ID<=3)return true;
		return n<=15&&K<=200;
	}

	bool ans;
	char T[N];
	int hT[N];

	void dfs(int u,const int lim) {
		if(u>lim) {
			T[u]='\0',Hash(lim,T,hT);
			if(check(lim,T,hT)&&Test(lim,T,hT)==K)ans=true;
			return;
		}
		T[u]='0',dfs(u+1,lim);
		if(ans)return;
		T[u]='1',dfs(u+1,lim);
	}

	int Main() {
		ans=false;
		FOR(m,n,15) {
			dfs(1,m);
			if(ans)break;
		}

		if(!ans) {
			puts("Impossible");
			return 0;
		}
		printf("%s\n",T+1);
		return 0;
	}
}

namespace Sub2 {
	constexpr int N(50*4+10),M(2e3+10);
	int n0;
	int f[N][M],fa[N][M];

	bool Check() {
		if(4<=ID&&ID<=6)return true;
		FOR(i,1,n)if(S[i]!='0')return false;
		return true;
	}

	int cal(int m) {
		if(m<n)return m*(m+1)/2;
		return n*(n-1)/2+(m-n+1)*(n-1);
	}

	void DFS(int i,int j) {
		if(i<=0)return puts("NONONO"),void();
		int len(0);
		if(i==1) {
			len=f[i][j];
			FOR(k,1,len)putchar('0');
			puts("");
			return;
		}
		len=f[i][j]-f[i-1][fa[i][j]]-1;
		FOR(k,1,len)putchar('0');
		putchar('1');
		DFS(i-1,fa[i][j]);
	}

	int Main() {
		n0=n<<2;
		FOR(i,0,K)f[1][i]=INF;
		FOR(i,n,K) {
			if(cal(i)>K)break;
			f[1][cal(i)]=i;
		}

		FOR(i,1,n0-1) {
			FOR(j,0,K)f[i+1][j]=INF,fa[i+1][j]=-1;
			FOR(j,0,K)if(f[i][j]<INF)FOR(k,0,K) {
				if(j+cal(k)>K)break;
				if(f[i+1][j+cal(k)]>f[i][j]+1+k)
					f[i+1][j+cal(k)]=f[i][j]+1+k,fa[i+1][j+cal(k)]=j;
			}
		}

		int i0(0),ans(INF);
		FOR(i,1,n0)if(f[i][K]<ans)i0=i,ans=f[i][K];

		if(!i0)return puts("Impossible"),0;
		DFS(i0,K);
		return 0;
	}
}

int Main() {
	scanf("%d%d%s",&n,&K,S+1),Hash(n,S,hS);

	if(n==1) {
		if(S[1]=='0') {
			puts(!K?"0":"Impossible");
			return 0;
		}
	}

	if(Sub1::Check())return Sub1::Main();
	if(Sub2::Check())return Sub2::Main();
	return 0;
}

signed main() {
//	freopen("string2.in","r",stdin);
#ifdef zjh
	freopen(zjh ".in","r",stdin),freopen(zjh ".out","w",stdout);
#endif // zjh
	scanf("%d%d",&ID,&Cas),Init();
	while(Cas--)Main();
    return 0;
}
/*Impossible !!!!!!!!!!!!!!!!!!!!!!!!!!*/