/*
zhao bian yi ming ling zhao le yi xiao shi

di yi ci zuo jiao hu ti
yao kai freopen jiu ji le

bu hui qu log
*/
#include "perm.h"
int ct,ans[30010];
bool fl[30010];
std::vector<int> a;
void init(int c, int t) {
	ct=c;
    return;
}
std::vector<int> perm(int n) {
	for(int i=0;i<=n;ans[i]=fl[i]=0,i++);
	a.clear();
	if(ct==9||ct==10){
		int p=n-1;
		for(int i=n-2;i>=0;i--){
			int x=query(0,i);
			if(fl[x]){
				for(;fl[p];p--);
				ans[i+1]=p;
				fl[p]=1;
			}else{
				fl[x]=1;
				ans[i+1]=x;
			}
		}
		for(int i=0;i<n;a.emplace_back(ans[i]),i++);
		return a;
	}else{
		int l=0,r=n-1,p=n-1,p1=0,p2=n-1,lt,rt;
		for(;l<r;){
			int mid=(l+r)>>1;
			int x=query(l,mid);
			if(x)
				r=mid;
			else
				l=mid+1;
		}
		ans[l]=0;
		for(int i=n-2;i>=l;i--){
			int x=query(0,i);
			if(fl[x])
				continue;
			fl[x]=1;
			ans[i+1]=x;
		}
		for(int i=1;i<=l;i++){
			int x=query(i,n-1);
			if(fl[x])
				continue;
			fl[x]=1;
			ans[i-1]=x;
		}
		for(;;){
			for(;ans[p1];lt=ans[p1],p1++);
			if(p1==l)
				lt=-1;
			for(;ans[p2];rt=ans[p2],p2--);
			if(p2==l)
				rt=-1;
			if(p1==p2)
				break;
			for(;fl[p];p--);
			if(lt<rt)
				ans[p2]=p;
			else
				ans[p1]=p;
			fl[p]=1;
		}
		for(int i=0;i<n;a.emplace_back(ans[i]),i++);
		return a;
	}
/*    query(0, 3);
    query(3, 4);
    query(1, 5);
    query(3, 5);
    return std::vector<int>{4, 2, 5, 3, 0, 1};*/
}
