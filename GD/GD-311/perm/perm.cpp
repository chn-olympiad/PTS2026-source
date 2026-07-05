#include "perm.h"
using namespace std;
void init(int c,int t){
	return;
}
vector<int> perm(int n){
	vector <pair<int,int> > a(n);
	for(int i=0;i<n;i++) a[i]=make_pair(-1,-1);
	int L=0,R=0;
	int l=0,r=n-1,tmp=-1;
	if(query(0,0)==1){
		a[0]=make_pair(0,0),L=R=0;
	}
	else{
		l=1;
		while(l<=r){	
			int mid=(l+r)/2;
			if(query(l,mid)>0) r=mid-1,tmp=mid;
			else l=mid+1;
		}
		a[0]=make_pair(tmp,tmp);L=R=tmp;
	}
	for(int i=1;i<n;i++){
		if(query(L,R)>i){
			a[i]=make_pair(L+1,R-1);continue;
		}
		if(L>0){
			l=0,r=L-1,tmp=-1;
			while(l<=r){
				int mid=(l+r)/2;
				if(query(mid,R)>i) l=mid+1,tmp=mid;
				else r=mid-1;
			}
			if(tmp!=-1) a[i]=make_pair(tmp,tmp),L=tmp;
		}
		if(a[i]!=make_pair(-1,-1)) continue;
		l=R+1,r=n-1,tmp=-1;
		while(l<=r){
			int mid=(l+r)/2;
			if(query(L,mid)>i) r=mid-1,tmp=mid;
			else l=mid+1;
		}
		a[i]=make_pair(tmp,tmp),R=tmp;
	}
	vector <int> ans(n);
	vector <int> cnt(n);
	for(int i=0;i<n;i++) ans[i]=-1;
	for(int i=0;i<n;i++)
		if(a[i].first==a[i].second){
			ans[a[i].first]=i;
		}
		else {
			for(int j=a[i].first;j<=a[i].second;j++)
				cnt[j]++;
		}
	for(int i=2;i<n;i++){
		if(a[i].first==a[i].second) continue;
		int mn=0x3f3f3f3f,id=0;
		for(int j=a[i].first;j<=a[i].second;j++)
			if(ans[j]==-1 && mn>cnt[j]) mn=cnt[j],id=j;
		ans[id]=i;
	}
	return ans;
}


