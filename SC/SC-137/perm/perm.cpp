#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define pli pair<ll,int>
#define pil pair<int,ll>
#define pll pair<ll,ll>
#define fi first
#define se second
#define gtc getchar
#define ptc putchar
using namespace std;
const int N=3e4+5;
int n2;
int shujv;
bool used[N];
int ans[N];
int p[15][15];
int p9[N];
bool h[N];//p9数组中有没有i
vector<int> q;
bool find_ans;
int get_mex(int l,int r){
	for(int i=0;i<n2;i++){
		for(int j=l;j<=r;j++){
			if(ans[j]==i){
				break;
			}
			if(j==r){
				return i;
			}
		}
	}
	return n2;
}
void dfs(int now){
	if(now==n2){
		for(int i=0;i<n2;i++){
			q.push_back(ans[i]);
		}
		find_ans=1;
		return;
	}
	if(now==0){
		used[p[1][n2-1]]=1;
		ans[now]=p[1][n2-1];
		dfs(1);
	}
	else{
		for(int i=0;i<n2;i++){
			if(used[i]){
				continue;
			}
			bool ok=1;
			ans[now]=i;
			for(int j=0;j<=now;j++){
				if(get_mex(j,now)!=p[j][now]){
					ok=0;
					break;
				}
				if(!ok){
					break;
				}
			}
			if(!ok){
				continue;
			}
			used[i]=1;
			dfs(now+1);
			if(find_ans){
				return;
			}
			used[i]=0;
		}
	}
	return;
}
void init(int c,int t){
	shujv=c;
    return;
}
vector<int> perm(int n){
	n2=n;
	if(1<=shujv&&shujv<=3){
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				p[i][j]=query(i,j);
			}
		}
		for(int i=0;i<n;i++){
			used[i]=0;
		}
		q.clear();
		find_ans=0;
		dfs(0);
		return q;
	}
	else if(shujv==9||shujv==10){
		for(int i=0;i<n;i++){
			p9[i]=query(0,i);
			h[i]=0;
			used[i]=0;
		}
		for(int i=0;i<n;i++){
			h[p9[i]]=1;
		}
		q.clear();
		q.push_back(0);
		used[0]=1;
		int zz=1;//最小没用过的数
		int lst=0;
		for(int i=1;i<n;i++){
			if(zz<p9[i]){
				q.push_back(zz);
				used[zz]=1;
				++zz;
				while(used[zz]){
					++zz;
				}
			}
			else{
				for(int j=max(zz,lst+1);j<n;j++){
					if(h[j]==0&&used[j]==0){
						q.push_back(j);
						used[j]=1;
						lst=j;
						break;
					}
				}
				while(used[zz]){
					++zz;
				}
			}
		}
		return q;
	}
	else if(shujv==11||shujv==12){
		int l=0,r=n-1,mid;
		while(l<=r){
			mid=l+r>>1;
			if(query(0,mid)==0){
				l=mid+1;
			}
			else{
				r=mid-1;
			}
		}
		ans[l]=0;
		int zl=l,zr=l;
		while(zl!=0||zr!=n-1){
			if(zl==0){
				ans[zr+1]=zr-zl+1;
				++zr;
			}
			else if(zr==n-1){
				ans[zl-1]=zr-zl+1;
				--zl;
			}
			else{
				if(query(zl,zr+1)!=zr-zl+1){
					ans[zr+1]=zr-zl+1;
					++zr;
				}
				else{
					ans[zl-1]=zr-zl+1;
					--zl;
				}
			}
		}
		q.clear();
		for(int i=0;i<n;i++){
			q.push_back(ans[i]);
		}
		return q;
	}
	else if(shujv==13||shujv==14){
		for(int i=0;i<n;i++){
			ans[i]=i;
		}
		for(int i=0;i<n;i++){
			if(i*2<n){
				swap(ans[i],ans[i*2]);
			}
		}
		for(int i=0;i<n;i++){
			if(i*3<n){
				swap(ans[i],ans[i*3]);
			}
		}
		for(int i=1;i<n-i;i+=3){
			swap(ans[i],ans[n-i]);
		}
		int l=0,r=n-1,mid;
		while(l<=r){
			mid=l+r>>1;
			if(query(0,mid)==0){
				l=mid+1;
			}
			else{
				r=mid-1;
			}
		}
		swap(ans[0],ans[l]);
		q.clear();
		for(int i=0;i<n;i++){
			q.push_back(ans[i]);
		}
		return q;
	}
	else{
		q.clear();
		for(int i=0;i<n;i++){
			q.push_back(i);
		}
		return q;
	}
}