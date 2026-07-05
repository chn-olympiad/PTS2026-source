#include "perm.h"

int id,T;
void init(int c,int t){
	id=c;
	T=t;
	return;
}
std::vector<int> perm(int n){
	std::vector<int>ans(n<<1);
	ans.clear();
	if(9<=id&&id<=10){
		ans[0]=0;
		int now=n-2;
		int num=query(0,now);
		ans[n-1]=num;
		int nm=num;
		while(now!=0){
			int now_num=query(0,now-1);
			if(now_num==num){
				ans[now]=++nm;
				now--;
				continue;
			}
			else{
				num=now_num;
				ans[now]=num;
				now--;
			}
		}
	}
	else if(11<=id&&id<=12){
		int pos;
		for(int i=0;i<n;i++){
			if(query(i,i)==1){
				pos=i;
				break;
			}
		}
		int l,r;
		l=r=pos;
		ans[pos]=0;
		int now=1;
		while(l!=0&&r!=n){
			if(query(l-1,r)==now+1){
				l--;
				ans[l]=now;
				now++;
			}
			else{
				r++;
				ans[r]=now;
				now++;
			}
		}
	}
	else if(query(0,0)==1){
		ans[0]=0;
		int now=n-2;
		int num=query(0,now);
		ans[n-1]=num;
		int nm=num;
		while(now!=0){
			int now_num=query(0,now-1);
			if(now_num==num){
				ans[now]=++nm;
				now--;
				continue;
			}
			else{
				num=now_num;
				ans[now]=num;
				now--;
			}
		}
	}
	else if(query(n-1,n-1)==1){
		ans[n-1]=0;
		int now=1;
		int num=query(now,n-1);
		ans[0]=num;
		int nm=num;
		while(now!=n-1){
			int now_num=query(now+1,n-1);
			if(now_num==num){
				ans[now]=++nm;
				now++;
				continue;
			}
			else{
				num=now_num;
				ans[now]=num;
				now++;
			}
		}
	}
	else{
		int pos=0;
		for(int i=0;i<n;i++){
			if(query(i,i)==1){
				pos=i;
				break;
			}
		}
		int l,r;
		l=r=pos;
		ans[pos]=0;
		
	}
	return ans;
}
