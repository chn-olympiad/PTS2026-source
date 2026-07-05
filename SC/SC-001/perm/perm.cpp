#include "perm.h"
#include <vector>
using namespace std;
const int N=30005;
int a[N],b[N]; bool bj[N]; vector<int> res;
void init(int c,int t){
    return ;
}
vector<int> perm(int n){
	int i,j,k,x,p;
	for(i=0;i<n;i++) a[i]=-1,bj[i]=0;
	for(i=1,j=n;i<n;i++){
		x=query(i,n-1);
		if(x!=j) a[i-1]=j=x;
		if(!j) break;
	}
	for(p=i-1,i=n-2,j=n;i>=p;i--){
		x=query(0,i);
		if(x!=j) a[i+1]=j=x;
	}
	for(i=0;i<n;i++) if(a[i]>=0) bj[a[i]]=1;
	for(i=0;i<=p;i++) b[i]=(a[i]>=0)?a[i]:b[i-1];
	for(i=n-1;i>p;i--) b[i]=(a[i]>=0)?a[i]:b[i+1];
	for(i=0,j=k=p;i<n;i++){
		if(bj[i]) continue;
		while(j>=0&&a[j]>=0) j--;
		while(k< n&&a[k]>=0) k++;
		if(j>=0&&(k>=n||b[j]<b[k])) a[j--]=i;
		else a[k++]=i;
	}
	res.resize(n);
	for(i=0;i<n;i++) res[i]=a[i];
	return res;
}