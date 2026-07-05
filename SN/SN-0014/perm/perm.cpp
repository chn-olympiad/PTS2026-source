#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int fa[100005],ans[100005],id;
int find(int x){
	if(fa[x]==x){
		return x;
	}
	fa[x]=find(fa[x]);
	return fa[x];
}
void init(int c, int t) {
	id=c;
    return;
}
vector<int> q1(int n){
	for(int i=0;i<=n;i++){
		fa[i]=i;
	}
	int l=-1;
	for(int i=(1<<14);i!=0;i>>=1){
		if(l+i>n-1||query(0,l+i)!=0){
			continue;
		}
		l+=i;
	}
	l++;
	int r=l,now=1,o=0;
	ans[l]=0;
	fa[l]=l+1;
	while(now!=n){
		int u=0;
		if(o==0){
			u=query(l,n-1);
		}
		if(o==1||u==now){
			if(o==1){
				o=0;
			}
			while(l!=0){
				int k=rand()%2+1;
				if(k==2&&l-2>=0){
					if(query(l-2,r)==now){
						l-=2;
						continue;
					}
				}
				l--;
				int v=query(l,r);
				if(v==now){
					continue;
				}
				ans[l]=now;
				fa[l]=l+1;
				for(int i=now+1;i<v;i++){
					int w=find(l);
					ans[w]=i;
					fa[w]=w+1;
				}
				now=v;
				break;
			}
		}
		else{
			o=0;
			while(r!=n){
				int k=rand()%2+1;
				if(k==2&&r+2<n){
					if(query(l,r+2)==now){
						r+=2;
						continue;
					}
				}
				r++;
				int v=query(l,r);
				if(v==now){
					continue;
				}
				ans[r]=now;
				fa[r]=r+1;
				for(int i=now+1;i<v;i++){
					int w=find(l);
					ans[w]=i;
					fa[w]=w+1;
				}
				now=v;
				if(u==v){
					o=1;
				}
				else if(u>v){
					o=2;
				}
				break;
			}
		}
	}
	vector<int> h;
	for(int i=0;i<n;i++){
		h.push_back(ans[i]);
	}
	return h;
}
vector<int> q2(int n){
	for(int i=0;i<n;i++){
		ans[i]=-1;
	}
	int l=1,r=0,now=1;
	ans[0]=0;
	while(now!=n){
		r++;	
		int u=query(0,r);
		if(u==now){
			continue;
		}
		ans[r]=now;
		for(int j=now+1;j<u;j++){
			while(ans[l]!=-1){
				l++;
			}
			ans[l]=j;
		}
		now=u;		
	}
	vector<int> h;
	for(int i=0;i<n;i++){
		h.push_back(ans[i]);
	}
	return h;
}
vector<int> q3(int n){
	int l=-1;
	for(int i=(1<<14);i!=0;i>>=1){
		if(l+i>n-1||query(0,l+i)!=0){
			continue;
		}
		l+=i;
	}
	l++;
	int r=l,now=1;
	while(now!=n){
		if(l==0){
			r++;
			ans[r]=now;
			now++;
			continue;
		}
		if(r==n-1){
			l--;
			ans[l]=now;
			now++;
			continue;
		}
		l--;
		int v=query(l,r);
		r++;
		int u=query(l,r);
		if(u==now+2){
			if(v==now+1){
				ans[l]=now;
				ans[r]=now+1;
			}
			else{
				ans[l]=now+1;
				ans[r]=now;
			}
			now+=2;
			continue;
		}
		if(v==now+1){
			ans[l]=now;
			ans[l-1]=now+1;
			r--;
			l--;
		}
		else{
			ans[r]=now;
			ans[r+1]=now+1;
			r++;
			l++;
		}
		now+=2;
	}
	vector<int> h;
	for(int i=0;i<n;i++){
		h.push_back(ans[i]);
	}
	return h;	
}
vector<int> perm(int n){
	if(13<=id&&id<=14){
		return q1(n);
	}
	if(9<=id&&id<=10){
		return q2(n);
	}
	if(11<=id&&id<=12){
		return q3(n);
	}
	for(int i=0;i<=n;i++){
		fa[i]=i;
	}
	int l=-1;
	for(int i=(1<<14);i!=0;i>>=1){
		if(l+i>n-1||query(0,l+i)!=0){
			continue;
		}
		l+=i;
	}
	l++;
	int r=l,now=1,o=0;
	ans[l]=0;
	fa[l]=l+1;
	while(now!=n){
		int u=0;
		if(o==0){
			u=query(l,n-1);
		}
		if(o==1||u==now){
			if(o==1){
				o=0;
			}
			while(l!=0){
				l--;
				int v=query(l,r);
				if(v==now){
					continue;
				}
				ans[l]=now;
				fa[l]=l+1;
				for(int i=now+1;i<v;i++){
					int w=find(l);
					ans[w]=i;
					fa[w]=w+1;
				}
				now=v;
				break;
			}
		}
		else{
			while(r!=n){
				r++;
				int v=query(l,r);
				if(v==now){
					continue;
				}
				ans[r]=now;
				fa[r]=r+1;
				for(int i=now+1;i<v;i++){
					int w=find(l);
					ans[w]=i;
					fa[w]=w+1;
				}
				now=v;
				if(u==v){
					o=1;
				}
				else if(u>v){
					o=2;
				}
				else{
					o=0;
				}
				break;
			}
		}
	}
	vector<int> h;
	for(int i=0;i<n;i++){
		h.push_back(ans[i]);
	}
	return h;
}
