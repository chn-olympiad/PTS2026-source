#include "perm.h"
#include<map>
int zero_place=-1;
void init(int c, int t){
	if(c==9||c==10)zero_place=0;
    return;
}//Did I see it on cf?
std::map<int,std::map<int,int>> qry;
int my_query(int l,int r){
	if(qry.count(l)&&qry[l].count(r)){
		return qry[l][r];
	}
	else{
		return qry[l][r]=query(l,r);
	}
}
void ask(int ll,int rr,int lst,std::vector<int> &ans){
	if(ll!=0){
		bool flg=0;
		int val=lst;
		int l=0,r=ll-1,x=0;
		while(l<=r){
			int mid=(l+r)>>1;
			if(my_query(mid,rr)!=lst){
				x=mid;
				flg=1;
				l=mid+1;
			}
			else{
				r=mid-1;
			}
		}
		if(flg){
			val=my_query(x,rr);
			ans[x]=lst;
			for(int i=x+1,j=lst+1;i<=rr&&j<val;i++){
				if(ans[i]==-1){
					ans[i]=j;
					j++;
				}
			}
			return ask(x,rr,val,ans);
		}
	}
	if(rr!=ans.size()-1){
		int val=lst;
		int l=rr+1,r=ans.size()-1,x=ans.size()-1;
		while(l<=r){
			int mid=(l+r)>>1;
			if(my_query(ll,mid)!=lst){
				x=mid;
				r=mid-1;
			}
			else{
				l=mid+1;
			}
		}
		val=my_query(ll,x);
		ans[x]=lst;
		for(int i=x-1,j=lst+1;i>=ll&&j<val;i--){
			if(ans[i]==-1){
				ans[i]=j;
				j++;
			}
		}
		return ask(ll,x,val,ans);
	}
}
std::vector<int> perm(int n) {
	std::vector<int> ans(n,-1);
	qry[0][n-1]=n;
	if(zero_place==0){
		ans[0]=0;
		qry[0][0]=1;
		ask(0,0,1,ans);
	}
	else{
		int l=0,r=n-1,x=n-1;
		while(l<=r){
			int mid=(l+r)>>1;
			if(my_query(0,mid)!=0){
				r=mid-1;
				x=mid;
			}
			else{
				l=mid+1;
			}
		}
		ans[x]=0;
		ask(x,x,1,ans);
	}
	qry.clear();
	return ans;
}
