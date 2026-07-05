#include"perm.h"
#include<vector>
#include<map>
#include<set>
using namespace std;
void init(int c,int t){
	return;
}
vector<map<int,int>> result;
vector<int> res;	set<int> ps;
inline int ask(int l,int r){
	map<int,int> &cur=result[l];
	return cur.count(r)?cur[r]:(cur[r]=query(l,r));
}
inline void assign(int x,int v){
	ps.erase(x);	res[x]=v;	return;
}
vector<int> perm(int n){
	result=vector<map<int,int>>(n,map<int,int>());
	res=vector<int>(n,-1);
	ps=set<int>();
	for(int i=0;i<n;i++)
		ps.insert(i);
	int l=0,r=n-1;
	for(int x;l<r;)
		ask(l,x=(l+r)>>1)?(r=x):(l=x+1);
	assign(r,0);
	for(int i=1;i<n;i++){
		if(ask(l,r)>i){
			assign(*ps.lower_bound(l),i);
			continue;
		}
		if(ask(0,r)>i){
			int ll=0,rr=l-1;
			for(int x;ll<rr;)
				(ask(x=(ll+rr+1)>>1,r)>i)?(ll=x):(rr=x-1);
			assign(rr,i);	l=rr;
		}
		else{
			int ll=r+1,rr=n-1;
			for(int x;ll<rr;)
				(ask(l,x=(ll+rr)>>1)>i)?(rr=x):(ll=x+1);
			assign(rr,i);	r=rr;
		}
	}
	return res;
}