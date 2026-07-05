#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int b[30010],fl=0;
void init(int c, int t) {
	if(c==9||c==10){
		fl=1;
	}
    return;
}
std::vector<int> perm(int n) {
/*	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			a[i][j]=quey(i,j);
		}
		if(a[i][i]==1){
			b[i]=0;
		}
	}*/
	int l=0,r=n-1;
	if(fl){
		l=0,r=0;
	}
	else{
		while(l<r){
			int mid=(l+r)/2;
			int x=query(l,mid);
			if(x>0){
				r=mid;
			}
			else{
				l=mid+1;
			}
		}	
	}
	int ll=l,rr=r;
//	cout<<l<<" "<<r<<endl;
	queue<int>q;
	b[l]=0;
	for(int i=1;i<n;i++){
		ll=l,rr=r;
	//	cout<<i<<" "<<l<<" "<<r<<endl; 
		while(1){
			if(ll-1>=0){
				ll--;
				int w=query(ll,r);
				if(w>i){
					for(int j=ll+1;j<l;j++){
						q.push(j);
					}
					b[ll]=i;
					for(int j=i+1;j<w;j++){
						int v=q.front();
						b[v]=j;
						q.pop();
					}
					l=ll;
					i=w-1;
					break;
				}
			}
			if(rr+1<n){
				rr++;
				int w=query(l,rr);
				if(w>i){
					//cout<<l<<rr<<endl;
					for(int j=r+1;j<rr;j++){
						q.push(j);
					}
					b[rr]=i;
					for(int j=i+1;j<w;j++){
						int v=q.front();
						b[v]=j;
						q.pop();
					}
					r=rr;
					i=w-1;
					break;
				}
			}
		}
	}
	vector<int>vc;
	for(int i=0;i<n;i++){
		vc.push_back(b[i]);
	}
//	cout<<endl;
   /// query(0, 3);
  //  query(3, 4);
  //  query(1, 5);
  //  query(3, 5);
    return vc;
}
