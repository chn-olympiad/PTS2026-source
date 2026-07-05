#include "perm.h"

const int N=30010;
int C;
void init(int c, int t) {
	C=c;
	C*=1;
    return;
}
std::vector<int>ans;
int fl[N],fr[N];
bool vis[N];
std::vector<int>perm(int n) {
    ans.clear();
    fl[n-1]=fr[0]=n;
    int pos=0;
    for(int i=n-2;i>=0;--i){
		fl[i]=query(0,i);
		if(fl[i]==0){
			pos=i+1;
			break;
		}
	}
	fr[pos+1]=0;
	for(int i=1;i<=pos;++i){
		fr[i]=query(i,n-1);
	}
	for(int i=0;i<=n-1;++i)ans.push_back(0);
	ans[pos]=0;
	for(int i=n-2;i>=pos;--i){
		if(fl[i]<fl[i+1]){
			ans[i+1]=fl[i];
		}
	}
	for(int i=1;i<=pos;++i){
		if(fr[i]<fr[i-1]){
			ans[i-1]=fr[i];
		}
	}
	int l=0,r=n-1,tot=n-1;
	for(int i=0;i<=n-1;++i)vis[i]=false;
	for(int i=0;i<=n-1;++i)vis[ans[i]]=true;
	while((l<pos)||(r>pos)){
		if((l==pos)||((r>pos)&&(ans[l]>ans[r]))){
			while((l+1<pos)&&(ans[l+1]==0)){
				while((tot>0)&&vis[tot])--tot;
				++l;
				ans[l]=tot;
				vis[tot]=true;
			}
			++l;
			continue;
		}
		while((pos<r-1)&&(ans[r-1]==0)){
			while((tot>0)&&vis[tot])--tot;
			--r;
			ans[r]=tot;
			vis[tot]=true;
		}
		--r;
	}
    return ans;
}
