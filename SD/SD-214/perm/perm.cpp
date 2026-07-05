#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int tl[30010],tr[30010],st[30010],tp;
int ca,cb,cc;
void init(int c,int t) {
	ca=cb=cc=tp=0;
	if(c>=9&&c<=10)ca=1;
	if(c>=11&&c<=12)cb=1;
	if(c>=13&&c<=14)cc=1;
    return;
}
std::vector<int>perm(int n){
	vector<int>ans(n);
	int L,R,nw=1;
	if(ca==1){
    	L=R=0,ans[0]=0;
    	for(int i=0;i<n;i++)tl[i]=query(0,i);
    	for(int i=1;i<n;i++){
    		if(tl[i]>tl[i-1]){
    			ans[i]=nw;
    			for(int j=nw+1;j<tl[i];j++)ans[st[tp--]]=j;
    			nw=tl[i];
			}
    		else st[++tp]=i;
		}
		return ans;
	}
	if(cb==1){
    	for(int i=0;i<n;i++)tl[i]=query(0,i);
    	for(int i=1;i<n;i++){
    		if(tl[i]!=tl[i-1]){
    			ans[i]=0,L=R=i;
    			break;
			}
		}
		while(nw<n){
			if(nw<tl[R])ans[--L]=nw;
			else ans[++R]=nw;
			nw++;
		}
		return ans;
	}
	if(cc==1){
		int l=0,r=n-1;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(0,mid))r=mid;
			else l=mid+1;
		}
		L=R=l;
		while(nw<n){
			if(query(0,R)>nw){
				l=0,r=L-1;
				while(l<r){
					int mid=(l+r+1)>>1;
					if(query(mid,R)>nw)l=mid;
					else r=mid-1;
				}
				int t=query(l,R);
				ans[l]=nw;
				for(int i=l+1;i<L;i++)st[++tp]=i;
				for(int i=nw+1;i<t;i++)ans[st[tp--]]=i;
				L=l,nw=t;
			}
			else{
				l=R+1,r=n-1;
				while(l<r){
					int mid=(l+r)>>1;
					if(query(L,mid)>nw)r=mid;
					else l=mid+1;
				}
				int t=query(L,r);
				ans[r]=nw;
				for(int i=R+1;i<r;i++)st[++tp]=i;
				for(int i=nw+1;i<t;i++)ans[st[tp--]]=i;
				R=r,nw=t;
			}
		}
		return ans;
	}
	int l=0,r=n-1,flg=0;
	while(l<r){
		int mid=(l+r)>>1;
		//cout<<"$$$"<<mid<<endl;
		if(query(0,mid))r=mid;
		else l=mid+1;
	}
	L=R=l;
	if(l*2>n)flg=1;
	if(!flg)for(int i=0;i<n;i++)tl[i]=query(0,i);
	else for(int i=0;i<n;i++)tr[i]=query(i,n-1);
	while(nw<n){
		int ok;
		if(flg)ok=(tr[L]==nw);
		else ok=(tl[R]>nw);
		if(ok){
			int l=L,t;
			if(flg){
				while(tr[l]==nw)l--;
				t=query(l,R);
			}
			else{
				l--;
				while((t=query(l,R))==nw)l--;
			}
			ans[l]=nw;
			for(int i=l+1;i<L;i++)st[++tp]=i;
			for(int i=nw+1;i<t;i++)ans[st[tp--]]=i;
			L=l,nw=t;
		}
		else{
			int r=R,t;
			if(!flg){
				while(tl[r]==nw)r++;
				t=query(L,r);
			}
			else{
				r++;
				while((t=query(L,r))==nw)r++;
			}
			ans[r]=nw;
			for(int i=R+1;i<r;i++)st[++tp]=i;
			for(int i=nw+1;i<t;i++)ans[st[tp--]]=i;
			R=r,nw=t;
		}
		//cout<<"^"<<L<<" "<<R<<" "<<nw<<endl;
		//assert(query(L,R)==nw);
	}
	//assert(nw==n);
	//cout<<"ANS:";
	//for(int x:ans)cout<<x<<" ";
	//cout<<endl;
	return ans;
}
