#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define pb push_back
const int N=3e4+5;
int cnt;
//int query(int l,int r){
//	cout<<l<<' '<<r<<'\n';
//	cerr<<"*"<<cnt<<'\n';
//	int res;cin>>res;
//	return res;
//}
unordered_map<int,int>fl[N];
int Query(int l,int r){
	if(fl[r].count(l))return fl[r][l];
	return fl[r][l]=query(l,r);	
}
int find(int L,int R,int x,int n){
	int l=0,r=L,mid,ans=-1;
	while(l<=r)(mid=l+r>>1,Query(mid,R)>x?(l=mid+1,ans=mid):r=mid-1);
	if(~ans)return ans;l=R,r=n-1;
	while(l<=r)(mid=l+r>>1,Query(L,mid)>x?(r=mid-1,ans=mid):l=mid+1);
	return ans;
}
set<int>w;
vector<int>res;
void chk(int &L,int &R,int &cnt,int n){
	int tmp=find(L,R,cnt,n);++cnt;res[tmp]=cnt-1;
	if(tmp<L){for(int i=tmp+1;i<L;i++)w.insert(i);L=tmp;}
	else{ for(int i=R+1;i<tmp;i++) w.insert(i);R=tmp;}
}
std::vector<int>perm(int n){
	res.clear();res.resize(n);
	int L,R,pos;L=R=pos=find(0,0,0,n),cnt=1;
	while(cnt<n){
		if(cnt==R-L+1)chk(L,R,cnt,n);
		int tmp=Query(L,R);
		for(int i=cnt;i<tmp;i++)
			res[*w.begin()]=i,w.erase(w.begin());
		cnt=tmp;chk(L,R,cnt,n);
	}
//	for(int i:res)cerr<<i<<' ';cerr<<'\n';
	for(int i=1;i<=n;i++)fl[i].clear();
	assert(!w.size());
	return res;
}
void init(int c,int t){
}
//int main(){
//	int c,t,n;cin>>c>>t;cin>>n;
//	perm(n);
//}
