#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef set<int>::iterator iter;
#define mkp make_pair
#define fi first
#define se second
inline void chkx(int &x,int y){x=max(x,y);}
void init(int c, int t) {
    return;
}
const int maxn=50004;
int n,L,R;
set <int> pos;
int a[maxn];
map <pii,int> qwq;
struct BIT{
	int tr[maxn];
	inline void upd(int i,int val){for(;i<=n;i+=i&-i) chkx(tr[i],val);}
	inline int qur(int i){int res=0;for(;i;i&=i-1) res=max(res,tr[i]);return res;}
	inline void upD(int i,int val){upd(n-i+1,val);}
	inline int quR(int i){return qur(n-i+1);}
}T0,T1;
inline int qry(int x,int y){
	const pii mky=mkp(x,y);
	if(qwq.count(mky)) return qwq[mky];
	const int yys=query(x-1,y-1);
	qwq[mky]=yys,T0.upd(y,yys),T1.upD(x,yys);
	return yys;
}
inline int fd0(){
	int l=1,r=n,md;
	while(l<r){md=((l+r)>>1);(qry(l,md)>0)?(r=md):(l=md+1);}
	return l;
}
int stk[maxn],tp;
void Mky(int po,int val,int &j){
	int i;
	for(i=po;i>1;i--){if(qry(i,R)>val) break;}
	j=qry(i,R);
	iter it=pos.find(i);
	for(int k=val;k<j;k++) a[*it]=k,stk[++tp]=*it,++it;
	while(tp) pos.erase(stk[tp--]);
	L=i;
}
void Yys(int po,int val,int &j){
	int i;
	for(i=po;i<n;i++){if(qry(L,i)>val) break;}
	j=qry(L,i);
	iter it=pos.find(i);
	for(int k=val;k<j;k++) a[*it]=k,stk[++tp]=*it,--it;
	while(tp) pos.erase(stk[tp--]);
	R=i;
}
int sol(int val){
	int l=L-1,r=R+1,j;
	while(qwq.count(mkp(l,R))&&qwq[mkp(l,R)]<=val) l--;
	while(qwq.count(mkp(L,r))&&qwq[mkp(L,r)]<=val) r++;
	if(R==n||T0.qur(r)>val){
		Mky(l,val,j);
	}
	else if(L==1||T1.quR(l)>val){
		Yys(r,val,j);
	}
	else{
		bool fl=0;
		for(;l>=1&&r<=n;l--,r++){
			const int mky=qry(l,r);
			if(mky>val){
				fl=1;
				if(qry(L,r)>val){
					iter it=pos.find(r);
					R=r,j=qry(L,r);
					for(int k=val;k<j;k++) a[*it]=k,stk[++tp]=*it,--it;
					while(tp) pos.erase(stk[tp--]);
				}
				else{
					iter it=pos.find(l);
					L=l,j=qry(l,R);
					for(int k=val;k<j;k++) a[*it]=k,stk[++tp]=*it,++it;
					while(tp) pos.erase(stk[tp--]);
				}
				break;
			}
		}
		if(!fl){
			if(l>=1) Mky(l,val,j);
			else Yys(r,val,j);
		}
	}
	return j;
}
std::vector<int> perm(int N) {
	n=N;
    pos.clear(),qwq.clear();
	const pii mky=mkp(1,n);
    qwq[mky]=n,T0.upd(n,n),T1.upD(1,n);
    for(int i=1;i<=n;i++) pos.insert(i),T0.tr[i]=0,T1.tr[i]=0;
    L=R=fd0();a[L]=0,pos.erase(L);
    int v;
    for(v=1;v<n-1;){
    	v=sol(v);
	}
	iter ite=pos.begin();
	for(;v<=n-1;v++){
		a[*ite]=v,ite++;
	}
	vector <int> ans(n);
	for(int i=1;i<=n;i++) ans[i-1]=a[i];
    return ans;
}
