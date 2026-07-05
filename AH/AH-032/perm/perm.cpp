#include "perm.h"
#include<bits/stdc++.h>
#define debug(x) cerr<<"["<<#x<<"]: "<<x<<"\n";
#define ll long long
#define ull unsigned long long
#define ALL(x) x.begin(),x.end()
using namespace std;
const int INF=1e9;
const int MOD1=1e9+7,MOD2=998244353;
const int MOD=MOD1;
const int N=30005;
int cid;
void init(int c, int t) {
	cid=c;
    return;
}
int p[N];
int n_;
mt19937 rnd(20100817);
void solve1(){
	for(int i=0;i<n_;i++){
		p[i]=-1;
	}
	int l=0,r=n_-1;
	if(cid==9||cid==10){
		l=r=0;
	}
	while(l<r){
		int mid=(l+r)/2;
		if(query(l,mid)>0){
			r=mid;
		}else{
			l=mid+1;
		}
	}
	int nowl=l,nowr=l;
	int nowmex=1;
	p[l]=0;
	vector<int> vec;
	int lstr=1,lstl=1;
	for(int i=1;i<n_;i++){
		if(nowmex>i){
			p[vec.back()]=i;
			vec.pop_back();
			continue;
		}
		bool flg1=0;
		if(nowl==0||lstr>i){
			flg1=1;
		}else{
			if(lstl>i){
				flg1=0;
			}else{
				if(rnd()%2){
					int t=query(nowl,n_-1);
					if(t>i){
						lstr=t;
						flg1=1;
					}else{
						flg1=0;
					}
				}else{
					int t=query(0,nowr);
					if(t>i){
						lstl=t;
						flg1=0;
					}else{
						flg1=1;
					}
				}
			}
		}
		if(flg1){
			 for(int j=nowr+1;j<=n_-1;j++){
				 int t=query(nowl,j);
				 if(t>nowmex){
					 nowmex=t;
					 nowr=j;
					 p[j]=i;
					 break;
				 }else{
					 vec.push_back(j);
				 }
			 }
		}else{
			for(int j=nowl-1;j>=0;j--){
				 int t=query(j,nowr);
				 if(t>nowmex){
					 nowmex=t;
					 nowl=j;
					 p[j]=i;
					 break;
				 }else{
					 vec.push_back(j);
				 }
			 }
		}
	}
}
std::vector<int> perm(int n) {
	n_=n;
	solve1();
	vector<int> ans;
	for(int i=0;i<n;i++){
		ans.push_back(p[i]);
	}
	return ans;
}
