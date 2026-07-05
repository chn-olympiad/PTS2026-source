
#include "perm.h" 
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int lt[30005],rt[30005];
void update(int p,int l,int r){
	if(lt[p]==0&&rt[p]==0){
		lt[p]=l;
		rt[p]=r;
		return;
	}
	lt[p]=max(lt[p],l);
	rt[p]=min(rt[p],r);
	return;
}
vector<int> perm(int n) {
	vector<int>ans;
	ans.resize(n);
	memset(lt,0,sizeof(lt));
	memset(rt,0,sizeof(rt));
	int l=0,r=n-1,as=0;
	while(l<=r){
		int mid=(l+r)/2;
		int t=query(l,mid);
		if(t!=0){
			r=mid-1;
			as=mid;
			for(int i=0;i<t;i++){
				update(i,l,mid);
			}
		}
		else{
			l=mid+1;
		}
	}
	ans[as]=0;
	int la=as,lb=as,on=0;
	while(la!=0||lb!=n-1){
		if(la!=0&&query(la-1,lb)==on+2){
			la--;
			on++;
			ans[la]=on;
		}
		else{
			lb++;
			on++;
			ans[lb]=on;
		}
	}
//	cout<<endl;
//	for(int i=0;i<n;i++){
//		cout<<ans[i]<<' ';
//	}
//	cout<<endl;
	return ans;
}