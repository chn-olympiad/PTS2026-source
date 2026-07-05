#include "perm.h"
#include<bits/stdc++.h>
#include<cstdio>
const int N = 30004;
bool TaskA = false,TaskB = false;
int l[N],r[N];
int vis[1005][1005],cnt[1005];

void init(int c,int t){
	if(c == 9 || c == 10)
		TaskA = true;
	if(c == 11 || c == 12)
		TaskB = true; 
	return;
}
void exist(int num,int pos,int isex){
	if(isex == -1)	l[num] = pos+1;
	else	r[num] = pos;
}
std::vector<int> perm(int n){
	std::vector<int>ans(n); 
	if(TaskA){
		for(int i = 1;i < n;i++)	l[i] = 1,r[i] = n-1;
		ans[0] = 0;
		int k = 1;
		for(int i = 1;i < n;i++){
			int q = query(0,i);
			exist(q,i,-1);
			if(q > k){
				for(;k < q;k++)	exist(k,i,1);
				k++;
			}
		}
		for(int i = 1;i < n;i++)
			for(int j = l[i];j <= r[i];j++)
				if(ans[j] == 0){ans[j] = i;break;}
		return ans;
	}
	if(TaskB){
		int zpos = 0;
		int l = 0,r = n-1;
		while(l < r){
			int mid = (l+r)>>1;
			if(query(l,mid) == 0)
				l = mid+1;
			else
				r = mid;
		}
		zpos = r;
		ans[zpos] = 0;
		int x = zpos;
		int y = zpos;
		int k = 1;
		int xnow = 0;
		int ynow = 1;
		for(;x > 0 && y < n-1;){
			int q = query(x-xnow,y+ynow);
			if(q == k){
				if(xnow == 1){
					xnow=0,ynow=1;ans[++y] = k;
				}
				else{
					xnow=1,ynow=0;ans[--x] = k;
				}
			}
			else{
				if(xnow == 1)	ans[--x] = k;
				else	ans[++y] = k;
			}
			k++;
		}
		while(x > 0){
			ans[--x] = k;
			k++;
		}
		while(y < n-1){
			ans[++y] = k;
			k++;
		}
		return ans;
	}
	for(int i = 0;i < n;i++)	l[i] = 1,r[i] = n-1,cnt[i]=0;
	for(int i = 0;i < n;i++)
		for(int j = 0;j < n;j++)
			vis[i][j] = 0;
	for(int i = 0;i < n;i++){
		for(int j = i;j < n;j++){
			int q = query(i,j);
			for(int p = i;p <= j;p++)
				vis[q][p] = -1;
			for(int k = 0;k < q;k++)
				for(int p = i;p <= j;p++)
					if(vis[k][p] != -1)
						vis[k][p] = 1;
		}
	}
	for(int i = 0;i < n;i++)
		for(int j = 0;j < n;j++)
			if(vis[i][j] == 1)
				cnt[i]++;
	int zpos = n+1;
	for(int i = 0;i < n;i++){
		if(cnt[i] != 1)	continue;
		for(int j = 0;j < n;j++){
			if(vis[i][j] == 1 && ans[j] == 0 && j != zpos){
				if(i == 0)	zpos = j;
				ans[j] = i;break;
			}
		}
	}
	for(int i = 0;i < n;i++){
		if(cnt[i] == 1)	continue;
		for(int j = 0;j < n;j++){
			if(vis[i][j] == 1 && ans[j] == 0 && j != zpos){
				if(i == 0)	zpos = j;
				ans[j] = i;break;
			}
		}
	}
	return ans;
}
