#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
struct seg{
	int tr[120010];
	void clear(){
		memset(tr,0,sizeof tr);
	}
	void add(int l,int r,int s,int p){
		if(l==r){
			tr[p]=1;
			return ;
		}
		int mid=(l+r)/2;
		if(mid>=s)add(l,mid,s,p*2);
		if(mid+1<=s)add(mid+1,r,s,p*2+1);
		tr[p]=tr[p*2]+tr[p*2+1];
	}
	int ask(int l,int r,int s,int t,int p){
		if(l>=s and r<=t){
			return tr[p];
		}
		int mid=(l+r)/2,res=0;
		if(mid>=s)res+=ask(l,mid,s,t,p*2);
		if(mid+1<=t)res+=ask(mid+1,r,s,t,p*2+1);
		return res;
	}
	int fd(int l,int r,int n){
		while(l<r){
			int mid=(l+r)/2;
			if(ask(1,n,l,mid,1)<mid-l+1)r=mid;
			else l=mid+1;
		}
		return l;
	}
}tr;
int NUM,T,p[30010];
void init(int c,int t){
	NUM=c;
	T=t;
}

//int qwe[100010],tong[100010],nn;
//int query(int l,int r){
//	for(int i=0;i<=nn+5;i++)tong[i]=0;
//	for(int i=l;i<=r;i++){
//		tong[qwe[i]]++;
//	}
//	for(int i=0;i<=nn;i++){
//		if(tong[i]==0){
////			cout<<l<<' '<<r<<' '<<i<<endl;
//			return i;
//		}
//	}
//}//tag

vector<int> perm(int n){

//	nn=n;//tag

	tr.clear();
	for(int i=0;i<=n+5;i++)p[i]=-1;
	int l=1,r=n;
	while(l<r){
		int mid=(l+r)/2;
		int mex=query(l,mid);
		if(mex==0){
			l=mid+1;
		}else{
			r=mid;
		}
	}
	p[l]=0;
	tr.add(1,n,l,1);
	for(int i=1;i<n;i++){
		int ll=1,rr=n;
//		cout<<i<<' '<<l<<' '<<r<<' '<<query(l,r)<<"-----\n";
		if(query(l,r)>i){//在基准数区间内部
			int pla=tr.fd(l,r,n);
			tr.add(1,n,pla,1);
			p[pla]=i;
			continue;
		}else if(query(1,r)>i){//在基准数区间左侧
			ll=1;
			rr=l-1;
			while(ll<rr){
				int mid=(ll+rr+1)/2;
				int mex=query(mid,r);
//				cout<<mid<<' '<<r<<' '<<ll<<' '<<rr<<' '<<mex<<"qwe\n";
				if(mex>i){//在右侧
					ll=mid;
				}else{//在左侧
					rr=mid-1;
				}
			}
		}else{//在基准数区间右侧
			ll=r+1;
			rr=n;
			while(ll<rr){
				int mid=(ll+rr)/2;
				int mex=query(l,mid);
				if(mex>i){//在左侧
					rr=mid;
				}else{//在右侧
					ll=mid+1;
				}
			}
		}
		p[ll]=i;
		tr.add(1,n,ll,1);
		if(ll>r)r=ll;
		else if(ll<l)l=rr;
//		cout<<ll<<'-'<<i<<endl;
	}
	vector<int> res;
	for(int i=1;i<=n;i++)res.push_back(p[i]);
	return res;
}

/*
0 3
6
4 2 3 5 0 1
7
0 5 1 2 6 3 4
8
1 5 6 2 4 3 0 7
*/

//int main(){//tag
//	int NUM,T;
//	cin>>NUM>>T;
//	init(NUM,T);
//	while(T--){
//		int n;
//		cin>>n;
//		for(int i=1;i<=n;i++)cin>>qwe[i];
//		vector<int> ans;
//		ans=perm(n);
//		for(int i=0;i<n;i++){
//			cout<<ans[i]<<' ';
//		}
//		cout<<endl;
//	}
//	return 0;
//}