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
constexpr int N(1e3+10);

struct Ecat {
#define DE(...) E(#__VA_ARGS__,__VA_ARGS__)
	template<class T>void operator ()(const char *fmt,T a) { cerr<<fmt<<':'<<a<<".\n"; }

	template<class T,class...Types>void operator ()(const char *fmt,T a,Types...args) {
		while(*fmt^',')cerr<<*fmt++;
		return cerr<<':'<<a<<", ",(*this)(++fmt,args...);
	}
} E;

ifstream I,O,Ans;
//fstream I,O,Ans;

void Err(const char *fmt) {
	cerr<<fmt<<endl;
	exit(1);
}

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

char S[N],T[N];
int n,m,K;
int hS[N],hT[N];
string s,t,t0;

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

int Main() {
	I>>n>>K>>s,S[n+1]='\0';
	FOR(i,1,n)S[i]=s[i-1];

	O>>t,Ans>>t0;
	if(t=="Impossible") {
		if(t0=="Impossible")return cerr<<"OK"<<endl,0;
		Err("Not Impossible!!!!!!!!!!!!!!!");
	}
	if(t0=="Impossible")Err("Impossible!!!!!!!!!!!!!!!");

	if(t.size()!=t0.size())DE(t.size(),t[341],t0.size()),Err("Too Long!");

	m=t.size(),T[m+1]='\0';
	FOR(i,1,m)T[i]=t[i-1];
	Hash(n,S,hS),Hash(m,T,hT);

	if(!check(m,T,hT))Err("Not Sub!");
	if(Test(m,T,hT)!=K)Err("Wrong Answer!");
	return cerr<<"OK"<<endl,0;
}

signed main(int argv,char **argc) {
	if(argv<4)Err("FILE ERROR!");

	I=ifstream(argc[1]);
	O=ifstream(argc[2]);
	Ans=ifstream(argc[3]);

	int ID,Cas;
	I>>ID>>Cas,Init();

	DE(ID,Cas);

	while(Cas--)Main();
    return 0;
}