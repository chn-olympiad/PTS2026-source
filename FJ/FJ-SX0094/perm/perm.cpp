#include "perm.h"
#include<bits/stdc++.h>
#define pb push_back
#define FOR(i,a,b) for(int i=(a);i<=(b);++i)
#define ROF(i,a,b) for(int i=(a);i>=(b);--i)
using namespace std;
int casenum,casecnt;
const int N=30099;
int a[N];
bool cx[N];
struct emptypos{
	int lim,pos;
}b[N];
int tot_a;
int disabled_num[N],tot_b;
void init(int c, int t) {
	casenum=c,casecnt=t;
    return;
}
bool cmp(const emptypos &x,const emptypos &y){
	return x.lim<y.lim;
}
void my_init(){
	tot_a=0,tot_b=0;
	FOR(i,0,30000)a[i]=cx[i]=0;
}
std::vector<int> perm(int n) {
	my_init();
	vector<int>ans;
    int l=0,r=n-1,pre=n,zeropos;
    FOR(i,0,n-1)a[i]=0;
    while(1){
		++l;
		int x=l>r?0:query(l,r);
		if(x!=pre){
			a[l-1]=x;
			cx[x]=1;
			pre=x;
			if(x==0){
				zeropos=l-1;
				break;
			}
		}
	}
    l=0,r=n-1,pre=n;
    while(1){
		--r;
		if(r<zeropos)break;
		int x=l>r?0:query(l,r);
		if(x!=pre){
			a[r+1]=x;
			cx[x]=1;
			pre=x;
		}
	}
	
	FOR(i,0,n-1)if(!cx[i])disabled_num[++tot_b]=i;
	
	int lim=0;
	FOR(i,0,zeropos-1){
		if(a[i]!=0)lim=a[i];
		else{
			b[++tot_a]={lim,i};
		}
	}
	lim=0;
	ROF(i,n-1,zeropos+1){
		if(i==zeropos || a[i]!=0)lim=a[i];
		else{
			b[++tot_a]={lim,i};
		}	
	}
	sort(b+1,b+1+tot_a,cmp);
	FOR(i,1,tot_a){
		a[b[i].pos]=disabled_num[i];
	}
	FOR(i,0,n-1)ans.pb(a[i]);
	//cerr
	//FOR(i,0,n-1)printf("%d ",a[i]);
	//puts("");
	return ans;
}
/*

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

*/
