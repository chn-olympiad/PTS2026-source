#include "perm.h"
#include<set>
using namespace std;

const int MAXN=3e4+10;

int ql[MAXN],qr[MAXN],pl[MAXN],liml[MAXN],limr[MAXN];
//ql:qy(0,i)
//qr:qy(i,n-1)

void init(int c, int t){return;}

vector<int> perm(int n){
	vector<int> p;
	p.resize(n);
	for(int i=0;i<n;i++) pl[i]=ql[i]=qr[i]=liml[i]=0,limr[i]=n-1;
	ql[n-1]=qr[0]=n;
	for(int i=1;i<n;i++){
		qr[i]=query(i,n-1);
		if(qr[i]) pl[0]=i;
		else break;
	}
	for(int i=n-2;i>=pl[0];i--) ql[i]=query(0,i);
	int l=pl[0],r=pl[0],x=1;
	while(l>0||r<n-1){
		if(qr[l]>x){
			while(r<n-1&&ql[r]==x) r++;
			pl[x]=r;
			x=min(qr[l],ql[r]);
		}else{
			while(l&&qr[l]==x) l--;
			pl[x]=l;
			x=min(qr[l],ql[r]);
		}
	}
	for(int i=0;i<n;i++) if(pl[i]) p[pl[i]]=i;
	set<int> s;
	for(int i=0;i<n;i++) if(!p[i]&&i!=pl[0]) s.insert(i);
	for(int i=pl[0];i<n;i++) limr[ql[i]-1]=i;
	for(int i=n-2;~i;i--) limr[i]=min(limr[i],limr[i+1]);
	for(int i=0;i<=pl[0];i++) liml[qr[i]-1]=i;
	for(int i=n-2;~i;i--) liml[i]=max(liml[i],liml[i+1]);
	for(int i=0;i<n;i++){
		if(!pl[i]){
			auto x=s.lower_bound(liml[i]);
			p[*x]=i;s.erase(x);
		}
	}
	return p;
}
