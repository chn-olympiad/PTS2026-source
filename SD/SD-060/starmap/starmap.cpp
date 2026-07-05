#include "perm.h"
#include<bits/stdc++.h>
#define rd read()
#define ll long long
#define for_(a,b,c) for(int a=b;a<=c;++a)
#define For_(a,b,c) for(int a=b;a>=c;--a)
#define pb push_back
#define pi pair<ll,ll>
#define fs first
#define sc second
#define lbt(x) ((x)&(-(x)))
#define Cmax(a,b) (a=max(a,(b)))
#define Cmin(a,b) (a=min(a,(b)))
#define Cadd(a,b) (a=(a+(b))%MD)
#define Csub(a,b) (a=(a+MD-(b))%MD)
#define Cmul(a,b) (a=(a*(b))%MD)
#define il inline
using namespace std;
il ll read(){ll d=0;int f=0;char ch=getchar();while(!isdigit(ch)){if(ch=='-')f=1;ch=getchar();}while(isdigit(ch)){d=d*10+ch-'0';ch=getchar();}return f?-d:d;}
const int N=3e4+10;
int TESTID;
int a[N];
void init(int c, int t) {
	TESTID=c;
}

int pos0;
set<int>s;
int p[N];
std::vector<int> perm(int n) {
	vector<int>ret(n);
	s.clear();
	for_(i,0,n-1)s.insert(i);
	for_(i,0,n-1)p[i]=-1;
	pos0=-1;
	int L=0,R=n-2;
	int lst=n+1;
	for_(i,0,n-1)a[i]=-1;
	while(1){
		int res=query(L,R);
		if(res!=lst){
			a[R+1]=res;
			p[res]=R+1;
		}
		else{
			a[R+1]=-1;
		}
		if(!res){
			pos0=R+1;
			break;
		}
		if(L==R){
			a[0]=0;
			p[0]=0;
			pos0=L;
			break;
		}
		lst=res;
		--R;
	}
	assert(pos0!=-1);
	if(pos0!=0){
		lst=n+1;
		L=1,R=n-1;
		while(1){
			int res=query(L,R);
			if(res!=lst){
				a[L-1]=res;
				p[res]=L-1;
			}
			else{
				a[L-1]=-1;
			}
			if(L==R){
				break;
			}
			lst=res;
			if(L==pos0)break;
			++L;
		}
	}
	p[0]=pos0;
//	cout<<"!\n";
//	for_(i,0,n-1)cout<<a[i]<<" \n"[i==n-1];
//	for_(i,0,n-1)cout<<p[i]<<" \n"[i==n-1];
	for_(i,0,n-1)if(a[i]!=-1)s.erase(i);
	
	L=pos0,R=pos0;
	for_(i,1,n-1){
		if(p[i]!=-1){
			Cmin(L,p[i]);
			Cmax(R,p[i]);
			continue;
		}
		auto it=s.upper_bound(L);
		int pos=*it;
		a[pos]=i;
		s.erase(pos);
	}
	
	for_(i,0,n-1)ret[i]=a[i];
//	for_(i,0,n-1)cout<<a[i]<<" \n"[i==n-1];
	return ret;
}
