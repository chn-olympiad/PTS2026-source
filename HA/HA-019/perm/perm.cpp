#include "perm.h"

void init(int c,int t){
	return;
}
std::vector<int> perm(int n) {
    int l=0,r=n-1,mid,flag[30010],po[30010],q[30010],cnt=0,now,nowp;
    std::vector<int> ans;
    for(int i=1;i<=n;i++){
    	ans.push_back(0);
	}
	while(l<r){
		mid=(l+r)>>1;
		q[mid]=query(0,mid);
		if(q[mid]==0){
			l=mid+1;
		}
		else{
			r=mid;
		}
	}
	mid=l;
	flag[0]=1;
	po[l]=1;
	cnt++;
	if(q[mid]>cnt){
		for(int i=mid;i>=0;i--){
			if(po[i]) continue;
			now=query(i,mid);
			if(now>cnt){
				ans[i]=cnt;
				flag[cnt]=1;
				po[i]=1;
				nowp=i;
				cnt++;
				while(cnt<now){
					while(po[nowp]) nowp++;
					ans[nowp]=cnt;
					flag[cnt]=1;
					po[nowp]=1;
					cnt++;
					nowp++;
				}
				if(cnt==q[mid]){
					break;
				}
			}
		}
		for(int i=mid;i<n;i++){
			if(po[i]) continue;
			if(query(0,i)>cnt){
				ans[i]=cnt;
				cnt++;
				flag[cnt]=1;
				po[i]=1;
				nowp=i;
				while(cnt<now){
					while(po[nowp]) nowp--;
					ans[nowp]=cnt;
					flag[cnt]=1;
					po[nowp]=1;
					cnt++;
					nowp--;
				}
				if(cnt==q[mid]){
					break;
				}
			}
		}
	}
	else{
		for(int i=mid;i<n;i++){
			if(po[i]) continue;
			if(query(0,i)>cnt){
				ans[i]=cnt;
				cnt++;
				flag[cnt]=1;
				po[i]=1;
				nowp=i;
				while(cnt<now){
					while(po[nowp]) nowp--;
					ans[nowp]=cnt;
					flag[cnt]=1;
					po[nowp]=1;
					cnt++;
					nowp--;
				}
				if(cnt==q[mid]){
					break;
				}
			}
		}
		for(int i=mid;i>=0;i--){
			if(po[i]) continue;
			now=query(i,mid);
			if(now>cnt){
				ans[i]=cnt;
				flag[cnt]=1;
				po[i]=1;
				nowp=i;
				cnt++;
				while(cnt<now){
					while(po[nowp]) nowp++;
					ans[nowp]=cnt;
					flag[cnt]=1;
					po[nowp]=1;
					cnt++;
					nowp++;
				}
				if(cnt==q[mid]){
					break;
				}
			}
		}
	}
	for(int i=0;i<n;i++){
		if(po[i]) continue;
		ans[i]=cnt++;
	}
	return ans;
}
