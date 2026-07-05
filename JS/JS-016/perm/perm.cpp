#include"perm.h"
#include<vector>
#include<random>
#include<time.h>
#include<map>
#define M 30005
using namespace std;
bool p0;
void init(int c,int t){
	p0=9<=c&&c<=10;
	return;
}
int A[M],ch[M],p[M],n;
int st[M],tp;
mt19937_64 rnd(time(0));
map<pair<int,int>,int> mp;
inline int _query(int l,int r){
	auto it=mp.find({l,r});
	if(it!=mp.end()) return it->second;
	return mp[{l,r}]=query(l,r);
}
vector<int> perm(int n){
	::n=n,mp.clear(),mp[{0,n-1}]=n;
	for(int i=0;i<n;++i) A[i]=ch[i]=-1,p[i]=-1;
	int l=0,r=n-1,mid;
	if(!p0){
		while(l<r){
			mid=l+r>>1;
			if(_query(0,mid)) r=mid;
			else l=mid+1;
		}
	}
	A[l]=0,r=l;
	int c=l,ls=1;
	for(int i=1;i<n;){
		if(ch[i]==-1){
			int o=rnd()&1;
			if(l==0) o=0;
			else if(r==n-1) o=1;
			if(o){
				int v=_query(0,r);
				for(int j=i;j<v;++j) ch[j]=0;
				ch[v]=1;
			}else{
				int v=_query(l,n-1);
				for(int j=i;j<v;++j) ch[j]=1;
				ch[v]=0;
			}
		}
		if(ch[i]==0){
			while(ls<=i) ls=_query(--l,r);
			A[l]=i,i=ls;
		}else{
			while(ls<=i) ls=_query(l,++r);
			A[r]=i,i=ls;
		}
	}
	tp=0;
	for(int i=0;i<n;++i) if(~A[i]) p[A[i]]=i;
	for(int i=0;i<n;++i) if(p[i]==-1) st[++tp]=i;
	for(int i=n-1;i;--i) if(~p[i]){
		int x=p[i];
		if(x<c){
			for(int j=x+1;A[j]==-1;++j) A[j]=st[tp--];
		}else{
			for(int j=x-1;A[j]==-1;--j) A[j]=st[tp--];
		}
	}
	return vector<int>(A,A+n);
}
