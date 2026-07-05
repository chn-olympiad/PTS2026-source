#include "perm.h"
using namespace std;
int C;
void init(int c,int t){
	C=c;
	return;
}
int a[30005];
bool vis[30005];
vector<int> q;
vector<int> perm(int n){
    for(int i=0;i<n;i++){
    	a[i]=-1;
    	vis[i]=0;
	}
	q.clear();
	if(C==11||C==12){
		int l=0,r=n-1;
    	while(l<r){
		int mid=(l+r)/2;
		if(query(l,mid)!=0){
			r=mid;
		}
		else l=mid+1;
    	}
	    l=r;
	    a[r]=0;
	    int lst=1;
     	while(l>0||r<n-1){
		if(l>0){
			int x=query(l-1,r);
			if(x!=lst){
				l--;
				lst=x;
				a[l]=x-1;
				continue;
			}
		}
		if(r<n-1){
			int x=query(l,r+1);
			if(x!=lst){
			   lst=x;
			   r++;
			   a[r]=x-1;
			   continue;
			}
		}
	}
		for(int i=0;i<n;i++){
		q.push_back(a[i]);
	    }
	    return q;
	}
	if(C==9||C==10){
		int lst=1,qaq=0;
		a[0]=0;
		for(int i=1;i<n;i++){
			int x=query(0,i);
			if(x>lst){
				for(int j=qaq+1;j<=i;j++){
					a[j]=x-j+qaq;
				}
				qaq=i;
			    lst=x;
			}
		}
		for(int i=0;i<n;i++){	
		q.push_back(a[i]);
	    }
	    return q;
	}
	int lst=n;
	int y=query(1,n-1);
	a[0]=y;
	vis[y]=1;
	int z=n-1;
	for(int i=n-2;i>=0;i--){
		int x=query(0,i);
		if(x<lst){
			a[i+1]=x;
			vis[x]=1;
			lst=x;
		}
		else{
			while(vis[z])  z--;
			a[i+1]=z;
			vis[z]=1;
		}
	}
	for(int i=0;i<n;i++){
		q.push_back(a[i]);
	}
	return q;
}
