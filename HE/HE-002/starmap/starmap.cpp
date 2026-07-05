#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
#define lep(a,b,c) for(int a=(b);a<=(c);a++)
#define popct(p) __builtin_popcount(p)
using namespace std;
const int N=1e6+200;
mt19937 rd(time(0));
bool MB_1;

int cid,T;

void init(int c, int t) {
    cid=c,T=t;
	return;
}
int n,m,k,p;
int bs[510],b[510],a[N],tot; 
int calc() {
	int res=0;
	lep(i,0,n-1) res=res+popct(b[i])-(b[i]>>i&1);
	return res;
}

vector<int > A,B;


void starmap(int N, int M, int K, int P, vector<int> U,
    vector<int> V) {
    n=N,m=M,k=K,p=P;
    lep(i,0,n-1) bs[i]=b[i]=0;
    lep(i,0,m-1) {
    	int u=U[i],v=V[i];
    	bs[u-1]|=(1<<(v-1)),bs[v-1]|=(1<<(u-1));
    }
//    cout<<n<<" "<<m<<" "<<k<<'\n';
	    A.clear();
	    int ans=calc();
	    tot=0;
	    lep(i,0,(1<<n)-1) if(popct(i)==k) a[++tot]=i;
	    int ct=5000,lm=min(tot,p);
	    while(ct--) {
	    	B.clear();
	    	shuffle(a+1,a+1+tot,rd);
	    	lep(i,0,n-1) b[i]=bs[i];
	    	lep(e,1,lm) {
	    		B.push_back(a[e]);
	    		lep(i,0,n-1) if(a[e]>>i&1) b[i]^=a[e];
	    		int x=calc();
	    		if(x>ans) {
	    			ans=x;A=B;
	    		}
	    	}
	    }
	    report(ans/2);
	    for(int s:A) {
	    	B.clear();
	    	lep(i,0,n-1) if(s>>i&1) B.push_back(i+1);
//	    	cerr<<s<<" "<<' ';
			invert(B); 
	    }
//	    cerr<<'\n';
}

bool MB_2;

