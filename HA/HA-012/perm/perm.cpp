#include<bits/stdc++.h>
#include "perm.h"
int cs;
void init(int c,int t){cs=c;return;}
std::vector<int>perm(int n){
	std::vector<int>res;
	for(int i=1;i<=n;i++)res.emplace_back(114514);
	if(cs>=1&&cs<=8){
		int L=0,R=n-1;
		while(L<R){
			int mid=(L+R)/2;
			int tmp=query(L,mid);
			if(tmp==0)L=mid+1;
			else R=mid;
		}
		int l[105],r[105],now=0;
		l[0]=r[0]=L;
		for(int i=0;i<n;i++)res[i]=-1;
		for(int len=1;len<n;len++){
			L=l[now],R=r[now];
			for(int x=std::max(R-len,0);x<=L&&x+len<n;x++){
				int y=x+len;
				int tmp=query(x,y)-1;
				if(tmp<=now)continue; 
				for(int i=now+1;i<=tmp;i++)l[i]=x,r[i]=y;
				now=tmp;break;
			}
		}
		res[l[0]]=0;
		for(int i=1;i<n;i++){
			if(l[i]<l[i-1])res[l[i]]=i;
			else if(r[i]>r[i-1])res[r[i]]=i;
			else{
				for(int j=l[i];j<=r[i];j++)if(res[j]==-1){res[j]=i;break;}
			}
		}
	}else if(cs==9||cs==10){
		res[0]=0;
		for(int i=1;i<n;i++)res[i]=-1;
		int now=0;//当前确认了所有0-now的数字位置
		int j=0; 
		for(int i=1;i<n;i++){
			int tmp=query(0,i)-1;//接下来可以更新0-tmp 
			if(tmp>now){
				res[i]=now+1;
				int num=now+2;
				while(num<=tmp&&j<n){
					if(res[j]==-1)res[j]=num,num++;
					j++;
				}now=tmp;
			}
		}
	}else if(cs==11||cs==12){
		int l=0,r=n-1,now=n-1;//指当前还不知道的l,r边界
		while(l<r){
			int tmp=query(l+1,r);
			if(tmp==r-l)res[l]=now,l++;
			else res[r]=now,r--;
			now--;
		}res[l]=0;
	}else{for(int i=0;i<n;i++)res[i]=i;}
	return res;
}
