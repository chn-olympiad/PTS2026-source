#include "perm.h"
#include<queue>
#include<iostream>
using namespace std;

const int N=3e4+5;
priority_queue<int>mx;
priority_queue<int,vector<int>,greater<int> >mn;
vector<int>E[N],T[N];
int fa[N],ans[N],cnt[N],tot[N],a[N],tmp,now;
bool vis[N];
void init(int c,int t){
	return;
}
inline void work(int s,int t,int val){
	if(s>t) return;
//	cout<<s<<' '<<t<<' '<<val<<'\n'; 
	if(val>now+1){
		E[val].push_back(s);
		T[val].push_back(t);
		mx.push(s),mn.push(t);
		++cnt[s],++tot[t];
	}
}
int solve(int x){return x==fa[x]?x:fa[x]=solve(fa[x]);}
inline void del(int pos){fa[solve(pos)]=solve(pos+1);}
vector<int>perm(int n){
	vector<int>res;
	res.clear();
	for(int i=0;i<n;++i) res.push_back(-1),E[i].clear(),T[i].clear(),cnt[i]=tot[i]=0;
	while(!mx.empty()) mx.pop();
	while(!mn.empty()) mn.pop();
	for(int i=0;i<=n;++i) fa[i]=i;
	now=0;
	int l=0,r=n-1,mid,x,y,s,t;
	while(l!=r){
		mid=(l+r)>>1;
		tmp=query(l,mid);
		if(tmp) work(l,r=mid,tmp);
		else l=mid+1;
	}
	res[l]=0,del(l);
	s=l,t=l;
	for(now=1;now<n;++now){
	//	cout<<s<<' '<<t<<' '<<now<<' ';
		for(int i:E[now]) --cnt[i];
		for(int i:T[now]) --tot[i];
		while(!mx.empty()&&!cnt[mx.top()]) mx.pop();
		while(!mn.empty()&&!tot[mn.top()]) mn.pop();
		x=s,y=t;
		if(!mx.empty()) s=mx.top(),t=mn.top();
		else s=0,t=n-1;
	//	cout<<s<<' '<<t<<'\n';
		if(t-s+1-now==1||(s==x&&y==t)){
			//cout<<now<<" ";
			tmp=solve(s);
			res[tmp]=now,del(tmp);
		}
		else{
			tmp=-1;
			if(y!=n-1&&(x==0||(tmp=query(s,y))==now)){
				s=x;
				l=y,r=t;
				while(l+1!=r){
					mid=(l+r)>>1;
					tmp=query(x,mid);
					if(tmp>now) work(x,r=mid,tmp);
					else l=mid;
				}
				t=r;
			}
			else{
				t=y;
				if(tmp>now) work(s,y,tmp);
				l=s,r=x+1;
				while(l+1!=r){
					mid=(l+r)>>1;
					tmp=query(mid,y);
					if(tmp>now) work(l=mid,y,tmp);
					else r=mid;
				}
				s=l;
			}
			if(res[s]==-1) res[s]=now,del(s);
			else if(res[t]==-1) res[t]=now,del(t);
			else{
				tmp=solve(s);
				res[tmp]=now;
				del(tmp);
			}
		}
	}
	return res;
}
/*
0 1
6
4 2 3 5 0 1

*/
