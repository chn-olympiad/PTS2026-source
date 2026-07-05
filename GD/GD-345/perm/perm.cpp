#include "perm.h"
using namespace std;
const int N=2e6+10;

int k[N],x,tq,l,r,ql,qr,lq,rq,cnt,C,vis[N],mn[N],tt,h,rk[N];
void init(int c,int t) {C=c;return;}
vector<int> nlog(int n){
	vector<int> ans(n);
	for(int i=0;i<n;i++) mn[i]=vis[i]=rk[i]=k[i]=0,ans[i]=-1;
	l=0,r=n-1; tt=x=tq=ql=qr=lq=rq=cnt=0;
	while(l<=r){
		int mid=(l+r)>>1;
		if((tq=query(0,mid))) r=mid-1,k[0]=mid,rq=tq;
		else l=mid+1;
	} rk[0]=0;
	x=rq,rq=1,ql=qr=k[0],ans[k[0]]=0,vis[0]=1;
	for(int i=1;i<=n;i++){
		lq=rq;
		//cout<<x<<" "<<rq<<"\n";
		if(x>rq){
			l=0,r=ql-1;
			while(l<=r){
				int mid=(l+r)>>1; //cout<<"findl>"<<l<<" "<<mid<<" "<<r<<"\n";
				if((tq=query(mid,qr))>lq) l=mid+1,k[i]=mid,rq=tq;
				else r=mid-1;
				//cout<<"findl>"<<" =>"<<l<<" "<<mid<<" "<<r<<"\n";
			}
			//cout<<k[i-1]<<"->"<<k[i]<<" "<<lq<<"->"<<rq<<" ("<<k[i]<<","<<qr<<")\n\n";
			for(int j=k[i]+1;j<ql;j++) mn[j]=lq;
			ql=k[i];
		}
		else{
			l=qr+1,r=n-1;
			while(l<=r){
				int mid=(l+r)>>1; //cout<<"findr>"<<l<<" "<<mid<<" "<<r<<"\n";
				if((tq=query(ql,mid))>lq) r=mid-1,k[i]=mid,rq=tq;
				else l=mid+1;
				//cout<<"findr>"<<" =>"<<l<<" "<<mid<<" "<<r<<"\n";
			}
			//cout<<k[i-1]<<"->"<<k[i]<<" "<<lq<<"->"<<rq<<" ("<<ql<<","<<k[i]<<")\n\n";
			for(int j=qr+1;j<k[i];j++) mn[j]=lq;
			qr=k[i];
		}
		rk[++tt]=mn[k[i]]=ans[k[i]]=lq; vis[lq]=1;
		if(rq==n) break;
		if(x<=lq) x=query(0,qr);
	} cnt=0,h=1; rk[++tt]=n;
	for(int l=k[0],r=k[0];cnt<n&&h<=tt;++h){
		while(vis[cnt]&&cnt<rk[h]) ++cnt;
		while(mn[l]<=cnt&&l>=0){
				while(ans[l]!=-1&&l>=0) --l;
				while(vis[cnt]&&cnt<rk[h]) ++cnt;
				if(l<0||cnt>=rk[h]||cnt<mn[l]) break;
				vis[cnt]=1; ans[l]=cnt;
		}
		while(mn[r]<=cnt&&r<n){
				while(ans[r]!=-1&&r<n) ++r;
				while(vis[cnt]&&cnt<rk[h]) ++cnt;
				if(r>=n||cnt>=rk[h]||cnt<mn[r]) break;
				vis[cnt]=1; ans[r]=cnt;
		}
	}
//	for(int i=0;i<n;i++) cout<<mn[i]<<" ";
//	cout<<"\n\n";
//	for(int i=0;i<n;i++) cout<<ans[i]<<" ";
//	cout<<"\n\n";
//	cout<<"done.";
	return ans;
}
vector<int> O(int n){
	vector<int> ans(n); cnt=1;
	for(int i=0;i<n;i++) vis[i]=k[i]=0,ans[i]=-1;
	k[0]=vis[0]=1;
	for(int i=1;i<n;i++){
		k[i]=query(0,i);
		vis[k[i]]=1;
		if(k[i]!=k[i-1]) ans[i]=k[i-1];
	} 
	ans[0]=0; 
	for(int i=1;i<n;i++){
		while(vis[cnt]) ++cnt;
		if(ans[i]!=-1) continue;
		ans[i]=cnt; vis[cnt]=1;
	}
	return ans;
}
vector<int> perm(int n){
	if(8<C&&C<11) return O(n);
	return nlog(n);
}
