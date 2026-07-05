#include <vector>
#include <map>
#include "perm.h"
using namespace std;
const int N=3e4+10;
bool f1,f2,mk[N];
void init(int c, int t) {
	if(c==9||c==10)f1=1;
	if(c==11||c==12)f2=1;
    return;
}
map<pair<int,int>,int>H;
int ask(int l,int r){
	pair<int,int>val=make_pair(l,r);
	if(H.count(val))return H[val];
	int x;x=query(l,r);H[val]=x;
	return x; 
}
vector<int>perm(int n){
    vector<int>ans(n);H.clear();
    for(int i=0;i<n;i++)ans[i]=-1,mk[i]=0;
    int L=0,R=n-1,mid,res;
    if(f1){
    	L=R=0;
    	H[make_pair(0,0)]=1;
	}else{
		while(L<R){
			mid=(L+R)>>1;
			res=ask(0,mid);
			if(res>0)R=mid;
			else L=mid+1;
		} 
	}
	int l,r;
	ans[l=r=R]=0;
	for(int i=1;i<n;i++){
		if(mk[i])continue;
		int tmp;
		if(f2)tmp=ask(max(0,l-1),r);
		else tmp=ask(0,r);
		if(tmp>i){
			while(1){
				l--;
				tmp=ask(l,r);
				if(tmp>i)break;
			}
			ans[l]=i;
		}else{
			while(1){
				r++;
				tmp=ask(l,r);
				if(tmp>i)break;
			}
			ans[r]=i;
		}
		for(int j=i+1,p=l;j<tmp;j++){
			while(ans[p]!=-1)p++;
			ans[p]=j,mk[j]=1;
		}
	}
	return ans;
}

