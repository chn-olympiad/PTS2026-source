#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
typedef pair<int,int> pii;
#define fi first
#define se second
bool cmp(pii a,pii b){
	return a.fi>b.fi;
}
bool vis[N];
pii b[N];
void init(int c,int t){
	return ;
}
vector<int> perm(int n){
	vector<int>a;
	a.resize(n);
	for(int i=0;i<n;i++) vis[i]=0;
	for(int i=0;i<n;i++) a[i]=-1;
	int l=0,r=n-1;
	int cnt=0;
	a[0]=query(1,n-1),a[n-1]=query(0,n-2);
	vis[a[0]]=1,vis[a[n-1]]=1;
	while(l<r){
		if(a[l]>a[r]){
//			cout<<"solve l ";
			int p=a[l];
			l++;
			while(l<r){
				int t=query(l+1,r);
//				cout<<t<<"\n";
				if(t<p){
					a[l]=t;
					vis[t]=1;
					break;
				}
				b[++cnt]={p,l};
				l++;
			}
		}
		else{
//			cout<<"solve r ";
			int p=a[r];
			r--;
			while(l<r){
				int t=query(l,r-1);
				if(t<p){
					a[r]=t;
					vis[t]=1;
					break;
				}
				b[++cnt]={p,r};
				r--;
			}
		}
//		cout<<l<<" "<<r<<" "<<a[l]<<" "<<a[r]<<"\n";
	}
//	int l=0,r=0;
//	for(int i=0;i<n;i++){
//		if(query(i,i)>0){
//			l=r=i;
//			vis[0]=1;
//			a[i]=0;
//			break;
//		}
//	}
//	int now=1;
//	while(1){
//		if(query(l,n-1)>now){
//			while(r<=n-1){
//				r++;
//				int t=query(l,r);
//				if(t>now){
//					a[r]=now;
//					vis[now]=1;
//					break;
//				}
//				b[++cnt]={now,r};
//			}
//		}
//		else{
//			while(l>=0){
//				l--;
//				int t=query(l,r);
//				if(t>now){
//					a[l]=now;
//					vis[now]=1;
//					break;
//				}
//				b[++cnt]={now,l};
//			}
//		}
//		if(l==0&&r==n-1) break;
//		now=query(l,r);
////		cout<<l<<" "<<r<<" "<<now<<"\n";
//	}
	int pos=n-1;
	sort(b+1,b+cnt+1,cmp);
	for(int i=1;i<=cnt;i++){
		while(vis[pos]) pos--;
		a[b[i].se]=pos;
		vis[pos]=1;
	}
//	for(int i=0;i<n;i++) cout<<a[i]<<" ";
//	cout<<"\n";
	return a;
}

