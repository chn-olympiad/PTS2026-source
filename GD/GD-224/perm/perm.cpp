#include "perm.h"
#include<algorithm>

struct fl{
	int mn,id;
};
bool cmp(const fl &i,const fl &j){
	return i.mn==j.mn ? i.id<j.id : i.mn>j.mn;
}
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> ans(n);
	std::vector<bool> kn(n);
	std::vector<fl> vf;
	for(int i=0;i<n;i++) kn[i]=false;
	int mn=n,ze;
	for(int i=1,res=1;i<n;i++){
		res=query(i,n-1);
		if(!kn[res]){
			ans[i-1]=res,mn=res,kn[res]=true;
			if(!res){
				ze=i-1;
				break;
			}
		}
		else vf.emplace_back((fl){mn,i-1});
	}
	mn=n;
	for(int i=n-2,res=1;i>=ze;i--){
		res=query(0,i);
		if(!kn[res]) ans[i+1]=res,mn=res,kn[res]=true;
		else vf.emplace_back((fl){mn,i+1});
	}
	sort(vf.begin(),vf.end(),cmp);
	for(int i=0,j=n-1;i<(int)vf.size();i++){
		while(kn[j]) j--;
		ans[vf[i].id]=j--;
	}
    return ans;
}
