#include "perm.h"

#include<vector>
#include<map>
#include<algorithm>


void init(int c,int t)
{
	
}

namespace JZYU
{
	using i64=long long;
	
	struct Q{
		int l,r,ret;
	};
	struct Pii{
		int l,r;
	};
	bool operator<(Pii lhs,Pii rhs){
		return ((i64)lhs.l<<32|lhs.r)<((i64)rhs.l<<32|rhs.r);
	}
	
	int query(int l,int r){
		static std::map<Pii,int> ret;
		if(!ret.count(Pii{l,r}))
			ret[Pii{l,r}]=::query(l,r);
		return ret[Pii{l,r}];
	}
}

std::vector<int> perm(int n)
{
	using JZYU::query;
	
	std::vector<JZYU::Q> rec;
	
	rec.push_back({0,n-1,n});
	int zl=0,zr=n-1;
	while(zl<zr){
		const int mid=(zl+zr)>>1;
		
		JZYU::Q tmp={zl,mid,query(zl,mid)};
		
		if(tmp.ret){
			zr=mid;
			rec.push_back(tmp);
		}
		else{
			zl=mid+1;
			if(zl!=zr)
				rec.push_back({zl,zr,query(zl,zr)});
		}
	}
	rec.push_back({zl,zr,1});
	
	std::vector<int> ans(n,-1);
	std::vector<bool> used(n);
	used[0]=true;
	ans[zl]=0;
	
	int mex=1,dl=zl,dr=zr;//done l,and r
	for(int i=rec.size()-2;i>=0;i--)
	{
//		printf("dl=%d,dr=%d mex=%d\n",dl,dr,mex);
		
		if(rec[i].ret==mex)//noinfo
			continue;
		//binser
		int lstmex=mex,tmp=mex;
		if(rec[i].r!=dr)
		{
			int mxr=rec[i].r,mnr=dr;// get oucc
			while(mxr>mnr+1)
			{
				const int mid=(mxr+mnr)>>1;
				int ret=query(dl,mid);
				if(mex!=ret){
					mxr=mid;
					tmp=ret;
				}else{
					mnr=mid;
				}
			}
			
			dr=mxr;
			mex=query(dl,dr);
			//fill mex
			ans[dr]=lstmex;
			used[lstmex]=true;
			int cur=lstmex+1,tar=dr-1;
			while(cur<mex){
				while(~ans[tar]) tar--;
				ans[tar]=cur;
				used[cur]=true;
				cur++;
			}
			
			if(tmp!=mex)//miss sth at left->redo
			{
				i++;
				continue;
			}
			dl=rec[i].l;//done l
			if(tmp!=rec[i].ret)//miss sth at right -redo
			{
				i++;
				continue;
			}
		}
		if(rec[i].l!=dl)
		{
			int mxl=dl,mnl=rec[i].l;
			
			while(mxl>mnl+1)
			{
				const int mid=(mxl+mnl)>>1;
				int ret=query(mid,dr);
				if(mex!=ret){
					mnl=mid;
					tmp=ret;
				}else{
					mxl=mid;
				}
			}
			
			dl=mnl;
			mex=query(dl,dr);
			//fill mex
			ans[dl]=lstmex;
			used[lstmex]=true;
			int cur=lstmex+1,tar=dl+1;
			while(cur<mex){
				while(~ans[tar]) tar++;
				ans[tar]=cur;
				used[cur]=true;
				cur++;
			}
			
			if(tmp!=mex)//miss sth at right->redo
			{
				i++;
				continue;
			}
			dr=rec[i].r;//done r
			if(tmp!=rec[i].ret)//miss sth at left -redo
			{
				i++;
				continue;
			}
		}
	}
	
//	for(int i=0;i<n;i++)
//		printf("%02d ",ans[i]);
	
	return ans;
}
