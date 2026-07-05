#include "perm.h" 
#include<bits/stdc++.h>
#define mkp make_pair
using namespace std;
void init(int c,int t){
	return;
}
map<pair<int,int>,int>mp;
int qry(int l,int r){
	if(mp[mkp(l,r)])return mp[mkp(l,r)]%998244353;
	int res=query(l,r);
	if(res==0)mp[mkp(l,r)]=998244353;
	else mp[mkp(l,r)]=res;
	return res;
}
bool vis[33333];
int cnt,mex,lstnum;
std::vector<int>perm(int n){
	vector<int>res(n,-1);
	memset(vis,0,sizeof vis);
	mp.clear();
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)>>1;
		if(qry(l,mid)==0)l=mid+1;
		else r=mid;
	}
	res[l]=0;
	vis[0]=1,mex=lstnum=cnt=1;	
	while(cnt<n){
		if(qry(0,r)>mex){
			int ll=0,rr=l-1;
			while(ll<rr){
				int mid=((ll+rr)>>1)+1;
				if(qry(mid,r)>mex)ll=mid;
				else rr=mid-1;
			}
			mex=qry(ll,r);
			res[ll]=lstnum;vis[lstnum++]=1;++cnt;
			for(int x=ll+1;x<r&&lstnum<mex;++x){
				while(vis[lstnum])lstnum++;
				if(res[x]==-1&&lstnum<mex)res[x]=lstnum++,++cnt;
			}
			l=ll;
		}else{
			int ll=r+1,rr=n-1;
			while(ll<rr){
				int mid=(ll+rr)>>1;
				if(qry(l,mid)>mex)rr=mid;
				else ll=mid+1;
			}
			mex=qry(l,ll);
			res[ll]=lstnum;vis[lstnum++]=1;cnt++;
			for(int x=l+1;x<rr&&lstnum<mex;++x){
				while(vis[lstnum])++lstnum;
				if(res[x]==-1&&lstnum<mex)res[x]=lstnum++,++cnt;
			}
			r=rr;
		}
	}
	return res;
}//只会O(tn^2)做法，估分40，感觉T1是ad-hoc状物，T3是超长待机2状物，不太可做。本人没有资格评价T2。算上Day1的35，我总分还不如CSP-S1 2025，是否珂以退役了。
//自己随便弄的n=30000跑了0.9s，估计是没救了QAQ 四道能写的题各写了64行，可圈可点OWO
//最后，在此向WRJ、YSW和ZYM表白！（此处没有代指明星）（她们不会看到的，因为是机器评卷） 
