#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
void init(int c, int t) {
    return;
}
int n;
int len;
int l,r;
int now;
struct n1{
	int l,r;
	int val;
}dir[N];
int cnt;
int ans[N];
map<pair<int ,int > ,int >v;
int Query(int l,int r){
//	cout<<l<<' '<<r<<'\n';
	l--,r--;
	if(v[{l,r}]) return v[{l,r}];
	return v[{l,r}]=query(l,r);
//	if(v[{l,r}]) return v[{l,r}];
//	cout<<l<<' '<<r<<" ?\n";
//	int ans;cin>>ans;
//	return v[{l,r}]=ans;
}
int check(int l,int r,int x){
//	l=max(1,l);r=min(n,r);
	if(Query(l,r)==x) return 1;
	return 0;
}
int query_zero(){
	int ret=0;
	for(int i=1<<len;i;i>>=1){
		if(ret+i<=n&&check(1,ret+i,0)) ret+=i;
	}
	ret++;
	return ret;
}
int query_left(int x){
	int ret=l;
	for(int i=1<<len;i;i>>=1){
		if(ret-i>=1&&check(ret-i,r,x)) ret-=i;
	}
//	cout<<ret<<'\n';
	ret--;
//	cout<<ret<<'\n';
	return ret;
}
int query_right(int x){
	int ret=r;
	for(int i=1<<len;i;i>>=1){
		if(ret+i<=n&&check(l,ret+i,x)) ret+=i;
	}
//	cout<<ret<<'\n';
	ret++;
//	cout<<ret<<'\n';
	return ret;
}
bool cmp(n1 a,n1 b){
	if((a.r-a.l)==(b.r-b.l)) return a.l<b.l;
	return (a.r-a.l)<(b.r-b.l);
}
void Clear(){
	memset(dir,0,sizeof(dir));
	cnt=0;
	memset(ans,-1,sizeof(ans));
	v.clear();
}
int pop_sum(int x){
	int ret=0;
	while(x>(1<<ret)) ret++;
	return ret;
}
vector<int> perm(int nn) {
//	cout<<"De\n";
	Clear();
	n=nn;
	len=pop_sum(n);
	l=r=query_zero();
	ans[l]=0;
//	cout<<len<<'\n';
//	cout<<l<<' '<<r<<'\n';
	now=1;
//	cout<<now<<'\n';
//	cout<<"DE\n";
	while(now<n){
//		cout<<"Debug:"<<now<<'\n';
//		cout<<l<<' '<<r<<'\n';
		int nid;
		if(Query(1,r)>now){
//		cout<<"Debug:"<<now<<'\n';
			nid=query_left(now);
			l=nid;
		} 
		else{
//		cout<<"Debug:"<<now<<'\n';
			nid=query_right(now);
			r=nid;
		} 
//		cout<<"Debug:"<<now<<'\n';
//		cout<<l<<' '<<r<<'\n';
		ans[nid]=now;
		int nnow=Query(l,r);
		for(int i=now+1;i<nnow;i++){
			dir[++cnt]={l,r,i};
		}
		now=nnow;
//		cout<<"------------\n";
	}
	sort(dir+1,dir+cnt+1,cmp);
	for(int i=1;i<=cnt;i++){
		int L=dir[i].l;
		int R=dir[i].r;
		int val=dir[i].val;
		for(int j=L;j<=R;j++){
			if(ans[j]>=0) continue;
			ans[j]=val;
			break;
		}
	}
//	for(int i=1;i<=n;i++) cout<<ans[i]<<' ';
//	cout<<'\n';
	vector<int >gzq;
	for(int i=1;i<=n;i++) gzq.push_back(ans[i]);
//	cout<<"DE\n";
	return gzq;
}
