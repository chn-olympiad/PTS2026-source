#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
typedef std::vector<int> vi;
int vectestid;
void init(int c,int t){
	vectestid=c;
}
namespace SUBTASKC{
	vi ans;
	set<int> ablepos,nums;
	void use(int l,int r,int num){
		int pos=*ablepos.lower_bound(l);
		ablepos.erase(pos);
		nums.erase(num);
		ans[pos]=num;
	}
	vi perm(int n){
		
		ans.clear();
		ans.resize(n);
		int l,r;
		{
			int efl=0,efr=n-1;
			int ok;
			while(efl<=efr){
				int mid=(efl+efr>>1);
				if(query(0,mid)){
					ok=mid;
					efr=mid-1;
				}else{
					efl=mid+1;
				}
			}
			l=r=ok;
		}
		ans[l]=0;
		for(int i=0;i<n;i++)ablepos.insert(i);
		nums=ablepos;
		nums.erase(0);
		ablepos.erase(r);
		while(!nums.empty()){
			int cur=*nums.begin();
			int ok,remqval;
			{
				int efl=0,efr=l-1;
				while(efl<=efr){
					int mid=(efl+efr>>1);
					int tmp=query(mid,r);
					if(tmp>cur){
						remqval=tmp;
						ok=mid;
						efl=mid+1;
					}else{
						efr=mid-1;
					}
				}
			}
			{
				int efl=r+1,efr=n-1;
				while(efl<=efr){
					int mid=(efl+efr>>1);
					int tmp=query(l,mid);
					if(tmp>cur){
						remqval=tmp;
						ok=mid;
						efr=mid-1;
					}else{
						efl=mid+1;
					}
				}
			}
			use(ok,ok,cur);
			l=min(l,ok);
			r=max(r,ok);
			//printf("newnum %d %d\n",cur+1,remqval-1);
			for(int i=cur+1;i<remqval;i++){
				use(l,r,i);
			}
		}
		return ans;
	}
}
namespace SUBTASKB{
	vi perm(int n){
		int curmex=0;
		vi ans(n);
		int r;
		for(int i=0;i<n;i++){
			int newmex=query(0,i);
			if(newmex>curmex){
				ans[i]=curmex;
				if(curmex==0){
					r=i-1;
				}
				for(int j=curmex+1;j<newmex;j++){
					ans[r--]=j;
				}
				curmex=newmex;
			}
		}
		return ans;
	}
}
namespace SUBTASKA{
	vi perm(int n){
		vi ans(n);
		vi rem;
		int curmex=0;
		for(int i=0;i<n;i++){
			int newmex=query(0,i);
			if(newmex>curmex){
				ans[i]=curmex;
				for(int j=curmex+1;j<newmex;j++){
					ans[rem.back()]=j;
					rem.pop_back();
				}
				curmex=newmex;
			}else{
				rem.emplace_back(i);
			}
		}
		return ans;
	}
}
vi perm(int n){
	if(vectestid>=11&&vectestid<=12){
		return SUBTASKB::perm(n);
	}else if(vectestid>=9&&vectestid<=10){
		return SUBTASKA::perm(n);
	}else{
		return SUBTASKC::perm(n);
	}
}
