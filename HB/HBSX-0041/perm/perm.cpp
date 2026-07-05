#include "perm.h"
int id;
void init(int c, int t) {
	id=c;
    return;
}
std::vector<int> res(12);
int q[12][12],st[12];
int check(int l,int r){
	for(int i=0;i<=10;i++) st[i]=false;
	for(int i=l;i<=r;i++) st[res[i]]=true;
	for(int i=0;i<=10;i++) if(!st[i]) return i;
	return 10;
}
bool vis[12];
bool dfs(int d,int n){
	if(d==n){
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				if(check(i,j)!=q[i][j]) return false;
			}
		}
		return true;
	}
	for(int i=0;i<n;i++){
		if(vis[i]) continue;
		vis[i]=true;
		res[d]=i;
		if(dfs(d+1,n)) return true;
		vis[i]=false;
	}
	return false;
}
std::vector<int> perm(int n) {
	std::vector<int> ans(n);
	if(id<=3){
		for(int i=0;i<n;i++) res[i]=0,vis[i]=false;
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++) q[i][j]=query(i,j);
		}
		dfs(0,n);
		for(int i=0;i<n;i++){
			ans[i]=res[i];
		}
		return ans;
	}
    if(id<=8){
		int l=0,r=0;
		std::vector<bool> st(n+5);
		for(int i=0;i<n;i++) ans[i]=-1,st[i]=false;
		for(int j=0;j<n;j++){
			if(query(0,j)!=0){
				l=r=j;
				ans[j]=0;
				st[0]=true;
				break;
			}
		}
		while(l>0||r<n-1){
			int now=query(l,r);
			for(int j=l-1;j>=0;j--){
				if(query(j,r)!=now){
					l=j;
					ans[j]=now;
					st[now]=true;
					break;
				}
			}
			if(st[now]) continue;
			for(int j=r+1;j<n;j++){
				if(query(l,j)!=now){
					r=j;
					ans[j]=now;
					st[now]=true;
					break;
				}
			}
		}
		for(int i=0,j=0;i<n&&j<n;i++,j++){
			while(i<n-1&&ans[i]>-1) i++;
			while(j<n-1&&st[j]) j++;
			ans[i]=j;
			st[j]=true;
		}
		return ans;
	}
	if(id==9||id==10){
		ans[0]=0;
		std::vector<int> qs(n+5),st(n+5);
		for(int i=1;i<n;i++) ans[i]=-1,st[i]=0;
		for(int i=0;i<n;i++) qs[i]=query(0,i);
		int p=0;
		while(p<n){
			int num=qs[p];
			while(p<n-1&&qs[p+1]==num) p++;
			if(p==n-1) break;
			p++;
			st[num]=1;
			ans[p]=num;
		}
		for(int i=1,j=1;i<n&&j<n;i++,j++){
			while(i<n-1&&ans[i]>-1) i++;
			while(j<n-1&&st[j]) j++;
			ans[i]=j;
			st[j]=true;
		}
		return ans;
	}
	if(id==11||id==12){
		int k=0,minv=query(0,0);
		int l=0,r=n-1,mid;
		while(l<=r){
			mid=(l+r)>>1;
			if(query(0,mid)<=minv) l=mid+1;
			else k=mid,r=mid-1;
		}
		ans[k]=minv;
		for(int i=0;i<k;i++) ans[i]=query(i+1,n-1);
		for(int i=k+1;i<n;i++) ans[i]=query(0,i-1);
		return ans;
	}
}
