#include<bits/stdc++.h>
#include"starmap.h"
//#include"grader.cpp"
using namespace std;
#define ll long long
const int MAXN=505;
int n,m,k,p,cnt_q;bool d[MAXN],E[MAXN][MAXN];
bitset<MAXN> e[MAXN],I;
void init(int c,int t){}
void flip(int x,int y){e[x].flip(y);e[y].flip(x);}
void work(vector<int> s){
	++cnt_q;assert(cnt_q<=p);
//	for(int i:s) cerr<<i<<' ';cerr<<'\n';
	invert(s);
	I.reset();
	for(int i:s) I[i]=1;
	for(int i:s) e[i]^=I;
}
void starmap(int N,int M,int K,int P,vector<int> U,vector<int> V){
	n=N,m=M,k=K,p=P;cnt_q=0;
//	cerr<<"# solve "<<n<<' '<<k<<endl;
	for(int i=1;i<=n;i++){
		e[i].reset();
		d[i]=(~n&1);
		for(int j=1;j<=n;j++) e[i][j]=(i!=j);
	}
	for(int i=0;i<m;i++){
		flip(U[i],V[i]);
		d[U[i]]^=1;d[V[i]]^=1;
	}
	// find a graph closest to e
	
	int ans=n*(n-1),cnt=0;m=n*(n-1)/2-m;
	vector<int> idx;
	for(int i=1;i<=n;i++){
		if(d[i]) idx.push_back(i),cnt++;
	}
	if(k&1){
		ans-=cnt;
		for(int i=0;i<cnt;i+=2) flip(idx[i],idx[i+1]);
	}
	ans/=2;
	if(~k>>1&1){
		if((m-(k&1?cnt/2:0))&1){
			if(cnt==0) flip(1,2),flip(2,3),flip(3,1),ans-=3;
			else if(k&1){
				int x=idx[0],y=idx[1],z=1;
				while(z==x||z==y) z++;
//				cerr<<x<<' '<<y<<' '<<z<<'\n';
				flip(x,y);flip(y,z);flip(z,x);ans--;
			}else flip(1,2),ans--;
		}
	}
	report(ans);
	// goal: construct graph E
	// step 1: make n -> k+2
	while(n>k+2){
		int d=0;
		for(int i=1;i<n;i++) d+=e[n][i];
		if(d&1){
			assert(~k&1);
			vector<int> S;
			S.push_back(n);
			for(int i=1;i<n;i++) if(e[n][i]) S.push_back(i);
			for(int i=1;i<n;i++) if(!e[n][i]) S.push_back(i);
			S.resize(k);
			work(S);
		}
		vector<int> I;
		for(int i=1;i<n;i++) if(e[n][i]) I.push_back(i);
		for(int i=0;i<I.size();i+=2){
			int u=I[i],v=I[i+1];
			vector<int> J;
			for(int j=1;j<n;j++) if(j!=u&&j!=v) J.push_back(j);
			J.resize(k-2);
			J.push_back(n);J.push_back(u);
			work(J);
			J.pop_back();J.push_back(v);
			work(J);
		}
		n--;
	}
	// step 2: n = k+2
	// e[i][j] = E[i][j] ^ d[i] ^ d[j] ^ m
	// where e we know, want to find E
	
//	for(int i=1;i<=N;i++) {for(int j=1;j<=N;j++) cerr<<e[i][j];cerr<<'\n';}
//	cerr<<'\n';
	for(int m:{0,1}){
		// enumerate m
		// if n is odd, ensure E[i][j]=0
		memset(E,0,sizeof(E));
		// d[i]=\oplus_{j!=i} E[i][j]=\oplus_{j!=i} e[i][j]^d[i]^d[j]^m
		// when n is even, RHS = \oplus_{j!=i} e[i][j]^m
		memset(d,0,sizeof(d));
		for(int i=1;i<=n-(n&1);i++) for(int j=1;j<=n-(n&1);j++) if(i!=j&&(e[i][j]!=m)) d[i]^=1;
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(i!=j) E[i][j]=e[i][j]^d[i]^d[j]^m;
		bool ok=true;
		for(int i=1;i<=n;i++){
			bool di=0;
			for(int j=1;j<=n;j++) if(i!=j&&E[i][j]) di^=1;
			ok&=(di==d[i]);
		}
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(i!=j)
			ok&=(e[i][j]==(E[i][j]^d[i]^d[j]^m));
		bool s=0;
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) s^=E[i][j];
		ok&=(s==m);
		if(ok){
			for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(E[i][j]){
				vector<int> I;
				for(int k=1;k<=n;k++) if(k!=i&&k!=j) I.push_back(k);
				work(I);
			}
//			for(int i=1;i<=N;i++) {for(int j=1;j<=N;j++) cerr<<e[i][j];cerr<<'\n';}
//			cerr<<'\n';
			return;
		}
	}
	cerr<<"FAIL :("<<endl;
	exit(1);
}
