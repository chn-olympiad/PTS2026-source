//TeamA$2026SX_Day2*AC~
#include<bits/stdc++.h>
#include "perm.h"
const int MAXN=30005;
int cc,tt;
void init(int c, int t) {
	//std::freopen("perm.in","r",stdin);
	//std::freopen("perm.out","w",stdout);
	cc=c;
	tt=t;
    return;
}
std::vector<int> perm(int n) {
	//
	if(cc==9||cc==10){
		std::vector<int> ans;
	int a[MAXN]={0},b[MAXN]={0},vis[MAXN]={0};
    for(int i=1;i<n;i++){
		a[i]=query(0,i);
		if(a[i]!=a[i-1]){
			b[i]=a[i-1];
			vis[b[i]]=1;
		}
	}
	int vpos=0;
	vis[0]=1;
	for(int i=1;i<n;i++){
		if(!b[i]){
			while(vpos<n){
				vpos++;
				if(vis[vpos]==0){
					vis[vpos]=1;
					break;
				}
			}
			b[i]=vpos;
		}
	}
	for(int i=0;i<n;i++){
		ans.push_back(b[i]);
	}
    return ans;

	}//
	if(cc==11||cc==12){
		int zpos=0;
		bool flag=0;
		std::vector<int> ans;
		int a[MAXN]={0},b[MAXN]={0},vis[MAXN]={0};
		for(int i=0;i<n;i++){
			a[i]=query(0,i);
			if(a[i]!=0&&flag==0){
				flag=1;
				zpos=i;
			}
			if(a[i]!=a[i-1]){
				b[i]=a[i-1];
				vis[b[i]]=1;
			}
		}
		int vpos=n;
		vis[0]=0;
		for(int i=0;i<zpos;i++){
			while(vpos>0){
				vpos--;
				if(vis[vpos]==0){
					vis[vpos]=1;
					break;
				}
			}
			b[i]=vpos;
		}
		for(int i=0;i<n;i++){
			ans.push_back(b[i]);
		}
		return ans;
	}else{
		std::vector<int> ans;
		int b[MAXN],vis[MAXN];
		int l[MAXN],r[MAXN];int zpos=0;
		/*while(l<r){
			int a[MAXN]={0};
			int nl=0,nr=0;
			for(int i=l+1;i<=r;i++){
				int qq=query(i,r);
				a[i]=qq;nl=i;
				if(vis[qq]){
					break;
				}else{
					b[i-1]=qq;
					vis[qq]=1;
					if(!qq)zpos=i-1;
				}
			}
			for(int i=r-1;i>=l;i--){
				int qq=query(l,i);
				a[i]=qq;nr=i;
				if(vis[qq]){
					break;
				}else{
					b[i+1]=qq;
					vis[qq]=1;
					if(!qq)zpos=i+1;
				}
			}
			l=nl;
			r=nr;
		}*/
		for(int i=0;i<n;i++){
			r[i]=query(0,i);
			l[i]=query(i,n-1);
		}
		for(int i=0;i<n;i++){
			if(!vis[l[i]]&&l[i]!=l[i-1]){
				b[i]=l[i+1];
				vis[l[i+1]]=1;
				if(!l[i+1])zpos=i+1;
			}
		}for(int i=n-1;i>=0;i--){
			if(!vis[r[i]]&&r[i]!=r[i-1]){
				b[i]=r[i-1];
				vis[r[i-1]]=1;
				if(!l[i+1])zpos=i+1;
			}
		}
		int vpos=-1;
		for(int i=1;i<n;i++){
			if(!b[i]&&i!=zpos){
				while(vpos<n){
					vpos++;
					if(vis[vpos]==0){
						vis[vpos]=1;
						break;
					}
				}
				b[i]=vpos;
			}
		}
		for(int i=0;i<n;i++){
			ans.push_back(b[i]);
		}
		return ans;
	}
	//return std::vector<int>{4, 2, 5, 3, 0, 1};
}
