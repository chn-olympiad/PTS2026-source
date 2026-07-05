#include "perm.h"
#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
int ct;
struct P{
	int l,r;
}plc[30005];
void init(int c, int t){
	ct=c;
	return;
}
vector<int> perm(int n){
	vector<int>guess(n,-1);
	for(int i=0;i<n;i++)plc[i]=(P){-1,-1};
	int l=0,r=n-1,mid;
	
	// guess 0
	if(ct<9 || ct>10){
		while(l<r){
			mid=(l+r)/2;
			if(query(l,mid)>0)r=mid;
			else l=mid+1;
		}
		guess[l]=0;
	}
	else guess[0]=0,l=r=0;
	
	// guess 1 to n-1
	for(int k=1,kl,kr;k<n;k++){
		// printf("%d %d %d\n",k,l,r);
		if((l==0 && r==n-1)|| query(l,r)>k)
		    plc[k]=(P){l+1,r-1};
		else if(l>0 && query(0,r)>k){
			kl=0,kr=l;
			while(kr-kl>1){
				mid=(kl+kr)/2;
				// printf("BS:%d %d %d\n",kl,kr,mid);
				if(query(mid,r)>k)kl=mid;
				else kr=mid;
			}
			guess[kl]=k;// printf("EOF:%d %d\n",kl,k);
			l=kl;
		}
		else{
			kl=r,kr=n-1;
			while(kr-kl>1){
				mid=(kl+kr)/2;
				if(query(l,mid)>k)kr=mid;
				else kl=mid;
			}
			guess[kr]=k;
			r=kr;
		}
	}
	for(int i=0;i<n;i++)if(plc[i].l!=-1)
		for(int j=plc[i].l;j<=plc[i].r;j++)
		    if(guess[j]==-1){
		    	guess[j]=i;
		    	break;
			}
    //	printf("THE ANSWER:");
    //	for(int i=0;i<n;i++)printf("%d ",guess[i]);
    //	printf("\n");
    //	printf("THE GUESS:");
    //	for(int i=0;i<n;i++)
	//      printf("%d %d\n",plc[i].l,plc[i].r);
	return guess;
}
