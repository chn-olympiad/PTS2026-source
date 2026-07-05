#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

vector<int>ans;
int C;
int T;

void init(int c, int t){
	C=c;
	T=t;
	return;
}
int vis[100005];

int pos[100005];
int topp;

int wait[100005];
int topw;

inline void clear(int n){
	ans.clear();
	for (int i=1;i<=topw;i++){
		wait[i]=0;
	}
	for (int i=1;i<=topp;i++){
		pos[i]=0;
	}
	for (int i=1;i<=n;i++){
		vis[i]=0;
	}
	topp=0;
	topw=0;
	return;
}

vector<int> perm(int n){
	clear(n);
	ans.resize(n);
	for (int i=0;i<n;i++){
		ans[i]=-1;
	}
	
	if (C==9 || C==10){
		int lst=1;
		ans[0]=0;
		
		for (int i=1;i<n;i++){
			int k=query(0,i);
			if (k!=lst){
				for (int i=lst+1;i<k;i++){
					wait[++topw]=i;
				}
				ans[i]=lst;
				lst=k;
			}
			else{
				pos[++topp]=i;
			}
		}
		for (int i=1;i<=topp;i++){
			ans[pos[i]]=wait[i];
		}
		return ans;
	}
	
	
	
	if (C==11 || C==12){
		int pr=n-2;
		int k=query(0,pr);
		while (k!=0){
			ans[pr+1]=k;
			vis[k]=1;
			pr--;
			k=query(0,pr);
		}
		ans[pr+1]=0;
		for (int i=pr,j=1;~i;i--){
			while (vis[j]) j++;
			vis[j]=1;
			ans[i]=j;
		}
		return ans;
	}
	
	
	int L=0,R=n-1;
	while (L<=R){
		int mid=(L+R)/2;
		if (query(L,mid)==0){
			L=mid+1;
		}
		else{
			R=mid-1;
		}
	}
	ans[L]=0;
	int pl=L;
	int pr=L;
	int w=1;
	int k=0;
	int dif=0;
	vis[0]=1;
	while (w<n){
		if (query(0,pr)==w){
			L=pr+1;
			R=n-1;
			while (L<=R){
				int mid=(L+R)/2;
				k=query(pl,mid);
				if (k!=w){
					dif=k;
				}
				if (k==w){
					L=mid+1;
				}
				else{
					R=mid-1;
				}
			}
			for (int i=pr+1;i<L;i++){
				pos[++topp]=i;
			}
			pr=L;
			ans[L]=w;
			vis[w]=1;
			for (int i=w+1;i<dif;i++){
				wait[++topw]=i;
			}
			w=dif;
		}
		else{
			L=0;
			R=pl-1;
			while (L<=R){
				int mid=(L+R)/2;
				k=query(mid,pr);
				if (k!=w){
					dif=k;
				}
				if (k==w){
					R=mid-1;
				}
				else{
					L=mid+1;
				}
			}
			for (int i=pl-1;i>R;i--){
				pos[++topp]=i;
			}
			pl=R;
			ans[R]=w;
			vis[w]=1;
			for (int i=w+1;i<dif;i++){
				wait[++topw]=i;
			}
			w=dif;
		}
	}
	for (int i=wait[topw]+1;i<n;i++){
		wait[++topw]=i;
	}
	for (int i=1;i<=topw;i++){
		ans[pos[i]]=wait[i];
	}
	return ans;
}
