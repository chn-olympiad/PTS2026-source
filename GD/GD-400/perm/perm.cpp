#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
int sub1[11][11];
void init(int c,int t){
//	printf("----%d %d\n",c,t);
	C=c;
	T=t;
}
bool vis[30010];
int pre[30010],nxt[30010];
int find0(int n){
	int l=0,r=n-1,pos0=0;
	while(l<=r){
		int mid=(l+r)>>1;
		if(query(l,mid)==0)l=mid+1;
		else r=mid-1,pos0=mid;
	}
	return pos0;
}
void del(int pos){
//	printf("del %d now : %d %d\n",pos,pre[pos],nxt[pos]);
	if(pre[pos]!=-1)
		nxt[pre[pos]]=nxt[pos];
	pre[nxt[pos]]=pre[pos];
//	printf("tobe : %d %d\n",nxt[pre[pos]],pre[nxt[pos]]);
}
bool check(vector<int>ve){
//	printf(" @@@@@@@@@@ %d",ve.size());
	int n=ve.size();
//	for(int i=0;i<n;i++)
//		printf("%d ",ve[i]);
//	printf("\n");
	for(int i=0;i<n;i++){
		for(int j=0;j<n;j++)
			vis[j]=0;
		int now=0;
		for(int j=i;j<n;j++){
			vis[ve[j]]=1;
			while(vis[now])now++;
			if(now!=sub1[i][j])return false;
		}
	}
	return true;
}
vector<int>perm(int n){
	for(int i=0;i<n+5;i++)
		vis[i]=0;
//	printf("@@@%d\n",n);
	vector<int>ve(n,0);
	if(n<=10){
		memset(sub1,0,sizeof(sub1)); 
		for(int i=0;i<n;i++)
			for(int j=i;j<n;j++)
				sub1[i][j]=query(i,j);
		for(int i=0;i<n;i++)
			ve[i]=i;
//		printf("?????");

//		for(int i=0;i<n;i++)
//			printf("%d ",ve[i]);
//		printf("\n");
		if(check(ve))
			return ve;
		while(next_permutation(ve.begin(),ve.end())){
			
//	for(int i=0;i<n;i++)
//		printf(" %d",ve[i]);
//	printf("\n");
			if(check(ve))return ve;
		}
	}
	if(C==9||C==10){
		ve[0]=0;
		int las=1,now=1;
		vis[0]=1;
		for(int i=1;i<n;i++){
			int x=query(0,i);
			if(x!=las){
				ve[i]=las;
				vis[las]=1;
//				printf("%d %d\n",las,i);
				
				for(int j=las+1;j<x;j++){
//			printf("%d %d\n",j,vis[j]);
					while(ve[now]&&now<n)now++;
					ve[now]=j;
					vis[j]=1;
				}
				las=x;
			}
		}
		now=0;
		for(int j=0;j<n;j++){
			if(!vis[j]){
				while(ve[now]&&now<n)now++;
				ve[now]=j,vis[j]=1;
			}
		}
		return ve;
	}
	if(C==11||C==12){
		int las=n,s=0;
		for(int i=1;i<n;i++){
			int x=query(i,n-1);
			if(x>=las){
				s=i-2;
				break;
			}
			las=x;
			ve[i-1]=x;
			vis[x]=1;
		}
		for(int i=s;i<n-2;i++){
			int x=query(0,i);
			ve[i+1]=x;
			vis[x]=1;
		}
		for(int i=n-1;i>=0;i--)
			if(vis[i]==0){
				ve[n-1]=i;
				break;
			} 
//		for(int i=0;i<n;i++)
//			printf("%d ",ve[i]);
		return ve;
	}
	
	for(int i=0;i<n;i++)
		pre[i]=i-1,nxt[i]=i+1;
	//find 0
	int pos0=find0(n);
	del(pos0);
	ve[pos0]=0;
	/*
	int las=n;
	for(int i=1;i<n;i++){
		if(i==pos0)break;
		int x=query(i,n-1);
		if(x>=las)break;
		las=x;
		ve[i-1]=x;
		del(i-1);
	}
	las=n;
	for(int i=n-2;i>=0;i--){
		if(i==pos0)break;
		int x=query(0,i);
		if(x>=las)break;
		las=x;
		ve[i+1]=x;
		del(i+1);
	}
	*/
//	printf("%d\n",pos0);
	//do sth. 
	int now=1,L=pos0,R=pos0,cnt=1;
	for(;now<n&&L>=0&&R<n;){
		int x=query(L,n-1);
		if(x<=now){
			int l=0,r=L-1,pos=0,s=0;
			while(r>=0&&r>=L-3){
				if(r<0||r<L-3)break;
				s=query(r,R);
				if(s>now){
					pos=r;
					break;
				}
				r--;
			}
			if(pos==0)while(l<=r){
				int mid=(l+r)>>1,x=query(mid,R);
				if(x>now)pos=mid,s=x,l=mid+1;
				else r=mid-1;
			}
//			printf("left:ve[%d]=%d\n",pos,now);
			ve[pos]=now;
			L=pos;
			cnt++;
			del(pos);
			int cur=now;
			for(int j=nxt[L];j<=R;j=nxt[j]){
				if(cur+1>=s)break;
				if(ve[j]||j==pos0){
//					printf("@@@@@ %d\n",j);
					continue;
				}
				cur++;
				if(cur>=s)break;
//				printf("spec:ve[%d]=%d\n",j,cur);
				ve[j]=cur;
				cnt++;
				del(j);
			}
			now=s;
		}
		else{
			int l=R+1,r=n-1,pos=0,s=0;
			while(l<n&&l<=R+3){
				if(l>=n||l>=R+3)break;
				s=query(L,l);
//			printf("     %d %d %d\n",L,l,s); 
				if(s>now){
					pos=l;
					break;
				}
				l++;
			}
			if(pos==0)while(l<=r){
				int mid=(l+r)>>1,x=query(L,mid);
				if(x>now)pos=mid,s=x,r=mid-1;
				else l=mid+1;
			}
//			printf("right:ve[%d]=%d\n",pos,now);
			ve[pos]=now;
			R=pos;
			cnt++;
			del(pos);
			int cur=now;
			for(int j=nxt[L];j<=R;j=nxt[j]){
				if(cur+1>=s)break;
				if(ve[j]||j==pos0){
//					printf("@@@@@ %d\n",j);
					continue;
				}
				cur++;
				if(cur>=s)break;
//				printf("spec:ve[%d]=%d\n",j,cur);
				ve[j]=cur;
				cnt++;
				del(j);
			}
			now=s;
		}
		if(cnt==n||now==n)break;
	}
	return ve;
}
