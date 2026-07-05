#include<bits/stdc++.h>//已删除 #define int long long 
#include "perm.h"
#define rep(i,l,r,x) for(int i=(l);i<=(r);i+=(x))
#define per(i,r,l,x) for(int i=(r);i>=(l);i-=(x))
#define pr pair<int,int>
#define fr first
#define sc second
using namespace std;
const int N=1e5+5,INF=1e9;
int len;
int ans[N],fa[N];
map<pr,int> mp;
struct Node{
	int num,l,r;
}a[N];
void init(int c, int t);
int findnum(int l,int r){
	auto it=mp.find({l,r});
	if(it==mp.end())mp[{l,r}]=query(l,r);
	return mp[{l,r}];
}
int find0(int l,int r){
	if(l==r)return l;
	int mid=l+r>>1;
	if(findnum(l,mid))return find0(l,mid);
	else return find0(mid+1,r);
}
int js(int x){
	if(~x)return 1<<x;
	return 0;
}
bool cmp(Node a,Node b){
	if(a.r==b.r)return a.l<b.l;
	return a.r<b.r;
}
int findd(int x){
	if(x!=fa[x])fa[x]=findd(fa[x]);
	return fa[x];
}
void slove(vector<int> kq){
	int siz=kq.size();
	rep(i,0,siz,1)fa[i]=i;
	sort(a+1,a+len+1,cmp);
	rep(i,1,len,1){
		int w=lower_bound(kq.begin(),kq.end(),a[i].l)-kq.begin();
		w=findd(w);
		ans[kq[w]]=a[i].num;
		fa[w]=w+1;
	}
}
void clr(){
	rep(i,1,len,1)a[i]={0,0,0};
	len=0;
	mp.clear();
}
std::vector<int> perm(int n){//下标从 0 开始！！！ 
	fill(ans,ans+n,-1);
	int pos=find0(0,n-1);
	ans[pos]=0;
	int cnt=1;
	int L=pos,R=pos;
	while(1){
		bool f=0;
		if(L){
			int k=-1;
			while(1){
				k++;
				if(findnum(max(0,L-js(k)),R)>cnt){
					f=1;
					break;
				}
				if(L-js(k)<0)break;
			}
			k--;
			if(f){
				int l=max(0,L-js(k+1)),r=max(0,L-js(k));
				int res=-1;
				while(l<=r){
					int mid=l+r>>1;
					if(findnum(mid,R)>cnt)l=mid+1,res=mid;
					else r=mid-1;
				}
				ans[res]=cnt;
				int tmp=findnum(res,R);
				rep(i,cnt+1,tmp-1,1)a[++len]={i,res,R};
				cnt=tmp;
				L=res;
			}
		}
		if(!f&&R<n-1){
			int k=-1;
			while(1){
				k++;
				if(findnum(L,min(n-1,R+js(k)))>cnt)break;
				if(R+js(k)>=n)break;
			}
			k--;
			int l=min(n-1,R+js(k)),r=min(n-1,R+js(k+1));
			int res=-1;
			while(l<=r){
				int mid=l+r>>1;
				if(findnum(L,mid)>cnt)r=mid-1,res=mid;
				else l=mid+1;
			}
			ans[res]=cnt;
			int tmp=findnum(L,res);
			rep(i,cnt+1,tmp-1,1)a[++len]={i,L,res};
			cnt=tmp;
			R=res;
		}
		if((!L&&R==n-1)||cnt>=n)break;
	}
	vector<int> kq;
	rep(i,0,n-1,1){
		if(ans[i]==-1)kq.push_back(i);
	}
	slove(kq);
	vector<int> q;
	rep(i,0,n-1,1)q.push_back(ans[i]);
	clr();
	return q;
}
