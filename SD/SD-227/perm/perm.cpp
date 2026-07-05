#include <bits/stdc++.h>
#include "perm.h"
int C;
void init(int c,int t){
	C=c;
	return;
}
std::vector<int> perm(int n){
	if(C>=9&&C<=10){
		std::vector<int> ans(n,0);
		int lst=1;
		int head=1;
		for(int i=1;i<n;i++){
			int u=query(0,i);
			if(u!=lst){
				ans[i]=lst;
				int p=lst+1;
				lst=u;
				for(int j=head;j<n;j++){
					if(ans[j]!=0)continue;
					if(p==u){
						head=j;
						break;
					}
					ans[j]=p;
					p++;	
				}
			}
		}
		return ans;
	}
	if(C==11||C==12){
		std::vector<int>ans(n,0);
		int L=0;
		int R=n-1;
		int as=-1;
		while(L<=R){
			int mid=(L+R)>>1;
			int u=query(0,mid);
			if(u!=0)R=mid-1,as=mid;
			else L=mid+1;
		}
		int now=as;
		L=R=as;
		for(int i=1;i<n;i++){
			if(L==0||R==n-1)break;
			int u=query(L-1,R);
			if(u==i+1)ans[L-1]=i,L--;
			else ans[R+1]=i,R++;
			now=i;
		}	
		now++;
		if(L==0){
			for(int j=R+1;j<n;j++){
				ans[j]=now;
				now++;
			}
		}
		if(R==n-1){
			for(int j=L-1;j>=0;j--){
				ans[j]=now;
				now++;
			}
		}
		return ans;
	}
	std::vector<int>ans(n,0);
	int L=0;
	int R=-1;
	int head=0;
	int lst=0;
	int bj=0;
	std::deque<int>q;
	for(int i=0;i<n;i++){
		if(lst>i)continue;
		if(L==0&&R==n-1)break;
		if(L==0&&R!=-1){
			int head=0;
			if(q.empty())head=R+1;
			else head=q.front();
			for(int j=R+1;j<n;j++){
				int u=query(0,j);
				if(u!=lst){
					ans[j]=lst;
					int p=lst+1;
					lst=u;
					for(int k=head;k<n;k++){
						if(ans[k]!=0||k==bj)continue;
						if(p==u){
							head=k;
							break;
						}
						ans[k]=p;
						p++;	
					}
				}
			}		
			return ans;	
		}
		if(R==n-1){
			int head=0;
			if(q.empty())head=L-1;
			else head=q.back();
			for(int j=L-1;j>=0;j--){
				int u=query(j,n-1);
				if(u!=lst){
					ans[j]=lst;
					int p=lst+1;
					lst=u;
					for(int k=head;k>j;k--){
						if(ans[k]!=0||k==bj)continue;
						if(p==u){
							head=k;
							break;
						} 
						ans[k]=p;
						p++;
					}
				}
			}
			return ans;
		}
		if(L==0){
			int l=R+1;
			int r=n-1;
			int as=-1;
			while(l<=r){
				int mid=(l+r)>>1;
				int u=query(L,mid);
				if(u==lst)l=mid+1;
				else r=mid-1,as=mid; 
			}
			if(i==0){
				ans[as]=i;
				L=R=as;
				lst=1;
				bj=as;
				continue;
			}
			ans[as]=i;
			for(int j=R+1;j<=as-1;j++) q.push_back(j);
			R=as;
			int p=lst+1;
			int P=query(L,as);
			lst=P;
			while(p<P){
				ans[q.front()]=p;
				p++;
				q.pop_front();
			}
			continue;
		}
		if(R==n-1){
			int l=0;
			int r=L-1;
			int as=0;
			while(l<=r){
				int mid=(l+r)>>1;
				int u=query(mid,R);
				if(u==lst)r=mid-1;
				else l=mid+1,as=mid;
			}
			ans[as]=i;
			for(int j=as+1;j<L;j++)q.push_front(j);
			L=as;
			int p=lst+1;
			lst=query(L,R);
			while(p<lst){
				ans[q.front()]=p;
				p++;
				q.pop_front();
			}
			continue;
		}
		int Pl=query(0,R);
		if(Pl==lst){
			int l=R+1;
			int r=n-1;
			int as=-1;
			while(l<=r){
				int mid=(l+r)>>1;
				int u=query(L,mid);
				if(u==lst)l=mid+1;
				else r=mid-1,as=mid; 
			}
			ans[as]=i;
			for(int j=R+1;j<=as-1;j++) q.push_back(j);
			R=as;
			int p=lst+1;
			int P=query(L,as);
			lst=P;
			while(p<P){
				ans[q.front()]=p;
				p++;
				q.pop_front();
			}
			continue;
		}
		else{
			int l=0;
			int r=L-1;
			int as=0;
			while(l<=r){
				int mid=(l+r)>>1;
				int u=query(mid,R);
				if(u==lst)r=mid-1;
				else l=mid+1,as=mid;
			}
			ans[as]=i;
			for(int j=as+1;j<L;j++)q.push_front(j);
			L=as;
			int p=lst+1;
			lst=query(L,R);
			while(p<lst){
				ans[q.front()]=p;
				p++;
				q.pop_front();
			}
			continue;
		}
		if(L==R)break;
	}
	int p=lst;
	while(!q.empty()){
		ans[q.front()]=p;
		p++;
		q.pop_front();
	}
	return ans;
}
