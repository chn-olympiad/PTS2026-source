#include "perm.h"


const int N=2e6+5;
int C;
void init(int c, int t) {
	C=c;
    return;
}
int stk[N],sten;

std::vector<int> perm(int n) {
	sten=0;
	std::vector<int > ans;
	ans.resize(n);
	if(C==9||C==10){
		for(int i=1,lst=1;i<n;++i){
			int cur=query(0,i);
			stk[++sten]=i;
			if(lst!=cur){
				for(int j=lst;j<cur;++j)
					ans[stk[sten--]]=j;
			}
			lst=cur;
		}
		return ans;
	} 
	int l=0,r=n-1,val=1;
	while(l<r){ // 此过程预估最高消耗 16 
		int mid=(l+r)>>1;
		if(!query(0,mid)) l=mid+1;
		else r=mid;
	}
	if(C==11||C==12){ // 数据特色可以特别处理 
		while(l!=0||r!=n-1){
			if(r==n-1||query(l,n-1)==val){ // 说明 val 实际上在 l 左侧 
				--l;
				int cur=val+1;
				ans[l]=val;
				
				val=cur;
			}else{
				++r;
				int cur=val+1;
				ans[r]=val;
				
				val=cur;
			}
		}
		return ans;
	}
	if(C==13||C==14){ // 数据随机，此时二分相当占优 
		while(l!=0||r!=n-1){
			if(r==n-1||query(l,n-1)==val){ // 说明 val 实际上在 l 左侧 
				int pl=0,pr=l-1;
				while(pl<pr){
					int mid=(pl+pr+1)>>1;
					if(query(mid,r)==val) pr=mid-1;
					else pl=mid;
				}while(l!=pl) --l,stk[++sten]=l;
				--sten;
				ans[l]=val;
				int cur=query(l,r);
				for(int i=val+1;i<cur;++i){
					ans[stk[sten--]]=i;
				}val=cur;
			}else{
				int pl=r+1,pr=n-1;
				while(pl<pr){
					int mid=(pl+pr)>>1;
					if(query(l,mid)==val) pl=mid+1;
					else pr=mid;
				}while(r!=pr) ++r,stk[++sten]=r;
				--sten;
				ans[r]=val;
				int cur=query(l,r);
				for(int i=val+1;i<cur;++i){
					ans[stk[sten--]]=i;
				}val=cur;
			}
		}
		return ans;
	}
	int L=query(0,r),R=query(l,n-1);
	while(l!=0||r!=n-1){
		if(r==n-1||L>R){ // 说明在左侧 
			--l;
			R=query(l,n-1);
			while(R==val) stk[++sten]=l--,R=query(l,n-1);
			ans[l]=val;
			int cur=std::min(L,R);
			for(int i=val+1;i<cur;++i){
				ans[stk[sten--]]=i;
			}val=cur;
		}else{
			++r;
			L=query(0,r);
			while(L==val) stk[++sten]=r++,L=query(0,r);
			ans[r]=val;
			int cur=std::min(L,R);
			for(int i=val+1;i<cur;++i){
				ans[stk[sten--]]=i;
			}val=cur;
		}
	}
	return ans;
}
/*
性质 A 提示了可以只安排有效位置，其余位置胡乱安排
性质 C 提示了当有效位置方向不固定时，可以考虑特殊处理得出有效位置方向，然后使用二分找到有效位置
n<=100 提示了 gm，不过得分判得很松 

当单词移动距离很小时，实际上二分十分吃亏。
不过假如数据随机，那么二分可以拿到很大的优势。

呈单谷时复杂度最劣 
*/