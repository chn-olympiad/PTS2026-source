#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c_;
void init(int c, int t) {
	c_=c;
    return;
}
long long myhash_(int l,long long r){
	return (l|(r<<16))+334;
}
map<pair<int,int> ,int>m;
int n_;
vector<int>le,ri;
int q_(int l,int r){
	if(r<l||l<0||r>n_-1)	return -1;
	if(l==0&&r==n_-1)	return n_;
	if(m.count({l,r}))	return m[{l,r}];
	else{
		int tmp=query(l,r);
		m[{l,r}]=tmp;

		return tmp;
	}
}
struct sct_{
	int l,r,id;
	bool operator < (const sct_& o) const{
		if(l!=o.l)	return l<o.l;
		else	return r<o.r;
	}
};
std::vector<int> perm(int n) {
	m.clear();
	n_=n;
	#define fi first
	#define se second
    le=vector<int>(n+5);
    ri=vector<int>(n+5,n-1);
    int pz;
   	for(int i=n-1;i>=0;i--){
		if(q_(0,i)==0){
			pz=i+1;
			break;
		}
   	}
	
	le[0]=ri[0]=pz;
	int la=q_(pz,n-1);
	for(int i=0;i<la;i++){
		le[i]=max(le[i],pz);
	}
	for(int i=pz-1;i>=0;i--){
		int tmp=q_(i,n-1);
		if(tmp!=la){
			le[la]=ri[la]=i;
			for(int j=la+1;j<tmp;j++){
				le[j]=max(le[j],i+1);
			}
		}
		la=tmp;
	}
	la=q_(0,pz);
	for(int i=0;i<la;i++){
		ri[i]=min(ri[i],pz);
	}
	for(int i=pz+1;i<=n-1;i++){
		int tmp=q_(0,i);
		if(tmp!=la){
			le[la]=ri[la]=i;
			for(int j=la+1;j<tmp;j++){
				ri[j]=min(ri[j],i-1);
			}
		}
		la=tmp;
	}
	vector<sct_ >p(n);
	vector<int>ans(n);
	for(int i=0;i<=n-1;i++){
		p[i]={le[i],ri[i],i};
	}
	sort(p.begin(),p.end());
	priority_queue<pair<int,int> >pq;//-r,id
	int now=0,i=0;
	while(now<=n-1){
		while(i<=n-1&&p[i].l<=now){
			pq.push({-p[i].r,p[i].id});
			i++;
		}
		ans[now++]=pq.top().se;
		pq.pop();
	}

    
    return ans;
}
