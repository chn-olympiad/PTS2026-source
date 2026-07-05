#include<bits/stdc++.h>
#include "perm.h"
//线段树处理l区间,r区间 
using namespace std;
const int N=3e4+5;
#define mid (l[i]+r[i]+1)/2
int l[N],r[N];
int stk[N];
void init(int c, int t) {
    return;
}
int stkno[N],stkl[N],stkr[N],cnt;
std::vector<int> perm(int n) {
	vector<int >perm_;
	for (int i=0;i<n;i++)	l[i]=0,r[i]=n-1,stk[i]=-1;
	int ans;
	cnt=0;
	while (l[0]<=r[0]){
//		cout<<query((l[0]+r[0])/2,r[0])<<" "<<l[0]<<" "<<r[0]<<"\n";
		if (query((l[0]+r[0])/2,r[0])){
			ans=(l[0]+r[0])/2;
			l[0]=(l[0]+r[0])/2+1;
		}
		else
			r[0]=(l[0]+r[0])/2-1;
	}
	stk[ans]=0;
	int ll=ans,rr=ans;
    for (int i=1;i<n;i++){
//		for (int i=0;i<n;i++)	cout<<stk[i]<<" "<<l[i]<<" "<<r[i]<<"\n";
//		cout<<"GAY\n";
//    	cout<<i<<" "<<ll<<" "<<rr<<"\n";
    	int ans;
    	int a=query(ll,rr);
    	if (a>i){
    		stkno[++cnt]=i;
    		stkl[cnt]=ll,stkr[cnt]=rr;
    		while (i-1>a)	i++;
    		continue;
		}
//		cout<<i<<" ";
		if (l[i]<ll){
			int a=query(l[i],rr);
			if (a>i){
//			cout<<"FK u";
				r[i]=ll-1;
				while (l[i]<=r[i]){
//					cout<<l[i]<<" "<<r[i]<<"\n";
					if (query(mid,rr)>i){
						ans=mid;
						l[i]=mid+1;
//						cout<<ans<<"??";
					}
					else
						r[i]=mid-1;
				}
				stk[ans]=i;
				ll=min(ll,ans);
				continue;
			}
		} 
		if (r[i]>rr){
			int a=query(ll,r[i]);
			if (a>i){
				l[i]=rr+1;
				while (l[i]<=r[i]){
//					cout<<l[i]<<" "<<r[i]<<" "<<mid<<"\n";
					if (query(ll,mid)>i){
						ans=mid;
						r[i]=mid-1;
					}
					else
						l[i]=mid+1;
				}
//				cout<<ans<<"??";
				stk[ans]=i;
				rr=max(rr,ans);
				continue;
			}
		}
	} 
	for (int i=1;i<=cnt;i++){
		for (int j=stkl[i];j<=stkr[i];j++){
			if (stk[j]==-1){
				stk[j]=stkno[i];
				break;
			}	
		}
	}
	for (int i=0;i<n;i++)	perm_.push_back(stk[i]);//cout<<stk[i]<<" ";
    return perm_;
}
