#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
const int N=3e4+10;
int c,t;
void init(int c,int t){
	::c=c,::t=t;
}
int ask2(std::vector<int>w,int len){
	std::vector<int>s(len);
	for(int x:w)s[x]=1;
	for(int i=0;i<len;i++){
		if(!s[i])return i;
	}
	return len;
}
map<int,bool>vis[N];
map<int,int>ans[N];
int b[200];
vector<int>a;
int getans(int i,int j){
	if(vis[i][j])return ans[i][j];
	vis[i][j]=1;
	return ans[i][j]=query(i,j);
}
int find1(int l,int r,int x,int mn){
	while(l<r-1){
		int mid=(l+r>>1);
		if(getans(mn,mid)>x)r=mid;
		else l=mid;
	}
	return l;
}
int find2(int l,int r,int x,int mx){
	while(l<r-1){
		int mid=(l+r>>1);
//		if(x==2)printf("-%d(%d %d)\n",getans(mid,mx),l,r);
		if(getans(mid,mx)>x)l=mid;
		else r=mid;
	}
	return l;
}
std::vector<int>perm(int n){
	for(int i=0;i<n;i++)ans[i].clear(),vis[i].clear();
	if(c==1||c==2||c==3){
		for(int i=0;i<n;i++){
			ans[i].clear(),vis[i].clear();
			for(int j=i+1;j<=n;j++)ans[i][j]=query(i,j-1);
		}
		a.clear();
		for(int i=0;i<n;i++)b[i]=i,a.emplace_back(i);
		do{
			for(int i=0;i<n;i++)a[i]=b[i];
			bool f=1;
			for(int l=0;l<n;l++){
				for(int r=l+1;r<=n;r++){
					f&=(ask2(vector<int>(a.begin()+l,a.begin()+r),n)==ans[l][r]);
	            }
			}
			if(f)return a;
		}while(next_permutation(b,b+n));
	}
	if(c==9||c==10){
		a.clear();
		for(int i=0;i<n;i++)ans[0][i]=query(0,i),a.emplace_back(0);
		int lst=0;
		for(int i=1,j=1;i<n;i++){
			if(ans[0][lst]>i){
				while(a[j])j++;
				a[j]=i;
				continue;
			}
			int r=n;
			while(lst<r-1){
				int mid=lst+r>>1;
				if(ans[0][mid]>i)r=mid;
				else lst=mid;
			}
			a[++lst]=i;
		}
		return a;
	}
	a.clear();
	for(int i=0;i<n;i++)a.emplace_back(0);
	int mn=0,mx=0;
	mn=mx=find1(0,n,0,mn)+1;
	if(c==11||c==12){
		for(int i=1,j1=mn-1,j2=mx+1;i<n;i++){
			if(getans(0,j2-1)>i)a[j1--]=i;
			else a[j2++]=i;
		}
//		for(int j=0;j<n;j++)printf("%d ",a[j]);
		return a;
	}
	for(int i=1,j1=mn-1,j2=mx+1;i<n;i++){
//		printf("?%d\n",getans(mn,mx));
//	printf("%d %d(%d)\n",mn,mx,i);
		if(getans(mn,mx)>i){
//			printf(".\n");
			while(j2<mx&&a[j2]){
//				printf("!\n");
				j2++;
			}
//			printf("%d %d\n",j1,j2);
			if(j2>=mx){
				while(a[j1]){
//					printf("?\n");
					j1--;
				}
				a[j1]=i;
			}
			else a[j2]=i;
//			for(int j=0;j<n;j++)printf("%d ",a[j]);
//			printf(",jh\n");
			continue;
		}
		if(getans(mn,n-1)>i){
			mx=find1(mx,n,i,mn),a[++mx]=i;
		}
		else{
			mn=find2(0,mn,i,mx),a[mn]=i;
		}
	}
	return a;
}