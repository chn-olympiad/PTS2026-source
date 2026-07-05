//SN-0011 liuyuhe fengdong B1-40
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){
	
}
const int N=30005;
int lca[N],rca[N],lcb[N],rcb[N],pr[N],sf[N];
struct qj{
	int l,r,id;
}cc[N];
inline bool operator<(qj x,qj y){
	return x.r==y.r?x.id<y.id:x.r<y.r;
}
inline bool cmp(qj x,qj y){
	return x.l<y.l;
}
set<qj>st;
vector<int>perm(int n){
	int zr=n-1;
	sf[0]=pr[n-1]=n,st.clear();
	for(int i=1;i<n;i++){
		sf[i]=query(i,n-1);
		if(!sf[i]){
			zr=i-1;
			break;
		}
	}
	for(int i=n-2;i>=zr;i--) pr[i]=query(0,i);
	cc[0]=(qj){zr,zr,0};
	for(int i=1;i<sf[zr];i++) lca[i]=zr+1,rca[i]=n-1;
	for(int i=zr-1;~i;i--){
		if(sf[i]==sf[i+1]) continue;
		lca[sf[i+1]]=rca[sf[i+1]]=i;
		for(int j=sf[i+1]+1;j<sf[i];j++)
			lca[j]=i+1,rca[j]=n-1;
	}
	for(int i=1;i<pr[zr];i++) lcb[i]=0,rcb[i]=zr-1;
	for(int i=zr+1;i<n;i++){
		if(pr[i]==pr[i-1]) continue;
		lcb[pr[i-1]]=rcb[pr[i-1]]=i;
		for(int j=pr[i-1]+1;j<pr[i];j++)
			lcb[j]=0,rcb[j]=i-1;
	}
	for(int i=1;i<n;i++)
		cc[i]=(qj){max(lca[i],lcb[i]),min(rca[i],rcb[i]),i};
	sort(cc,cc+n,cmp);
	vector<int>re;
	for(int i=0,j=0;i<n;i++){
		while(j<n&&cc[j].l==i) st.insert(cc[j++]);
		re.push_back((*st.begin()).id),st.erase(st.begin());
	}
	return re;
}
