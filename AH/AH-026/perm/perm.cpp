#include <bits/stdc++.h>
using namespace std;
#include "perm.h"

int a[30005];
map<pair<int,int>,int>mp;
struct node{
	int l,r;
}p[30005];
struct pp{
	int l,r,s;
}tree[1000005];
void pushup(int w){
	tree[w].s=tree[w*2].s+tree[w*2+1].s;
}
void build(int w,int l,int r){
	tree[w].l=l,tree[w].r=r;
	if (l==r){
		tree[w].s=1;
		return;
	}
	int mid=(l+r)/2;
	build(w*2,l,mid);
	build(w*2+1,mid+1,r);
	pushup(w);
}
void update(int w,int l,int x){
	if (tree[w].l==tree[w].r){
		tree[w].s+=x;
		return;
	}
	int mid=(tree[w].l+tree[w].r)/2;
	if (l<=mid) update(w*2,l,x);
	else update(w*2+1,l,x);
	pushup(w);
}
int query1(int w,int l,int r){
	if (tree[w].l>=l&&tree[w].r<=r) return tree[w].s;
	int mid=(tree[w].l+tree[w].r)/2,ans=0;
	if (l<=mid) ans+=query1(w*2,l,r);
	if (mid<r) ans+=query1(w*2+1,l,r);
	return ans;
}
void init(int c,int t){
	return;
}
vector<pair<int,int> >st;
map<pair<int,int>,bool>mp1;
std::vector<int> perm(int n){
	mp.clear();mp1.clear();
	mp[{0,n-1}]=n;mp1[{0,n-1}]=1;
	st.clear();
	memset(p,0,sizeof(p));
	for(int i=0;i<n;i++) a[i]=-1;
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r+1)/2;
		int rt=0;
		if (mp1[{0,mid}]) rt=mp[{0,mid}];
		else rt=query(0,mid);
		mp[{0,mid}]=rt;
		mp1[{0,mid}]=1;
		if(!rt) l=mid;
		else r=mid-1;
	}
	int po=0;
	if(mp1[{0,l}]) po=mp[{0,l}];
	else po=query(0,l);
	mp1[{0,l}]=1;
	mp[{0,l}]=po;
	if(po==0) l++;
	mp1[{l,l}]=1;
	mp[{l,l}]=1;
	for(int i=0;i<n;i++) if (i!=l) mp1[{i,i}]=1,mp[{i,i}]=0;
	int f=-1;
	int mex=1,pl=l,pr=l,w=l;
	a[l]=0;
	int rmax=0;
	st.push_back({0,l});
	while(mex<n&&pl>=0&&pr<n){
	//	cout<<mex<<endl;
		if (f==-1){
			int v=0;
			if (mp1[{0,w}]) v=mp[{0,w}];
			else v=query(0,w);
			mp1[{0,w}]=1;mp[{0,w}]=v;
			if (v>mex) f=0,rmax=v;
			else{
				f=1;
				if (mp1[{w,n-1}]) rmax=mp[{w,n-1}];
				else rmax=query(w,n-1);
				mp1[{w,n-1}]=1;mp[{w,n-1}]=rmax;
			}
		}
		if (f==0){
			pl--;
			for(;pl>=0;pl--){
		//		cout<<pl<<" "<<n-1<<endl;
				int rtp=0;
				if (mp1[{pl,n-1}]) rtp=mp[{pl,n-1}];
				else rtp=query(pl,n-1);
				mp1[{pl,n-1}]=1;mp[{pl,n-1}]=rtp;
				if (rtp!=mex) a[pl]=mex,st.push_back({mex,pl}),mex=rtp;
				if (rtp>=rmax){
					mex=rmax;
					rmax=rtp;
					break;
				}
			}
			f=!f; 
		}
		else{
			pr++;
			for(;pr<n;pr++){
	//			cout<<0<<" "<<pr<<endl;
				int rtp=0;
				if (mp1[{0,pr}]) rtp=mp[{0,pr}];
				else rtp=query(0,pr);
				mp1[{0,pr}]=1;mp[{0,pr}]=rtp;
				if (rtp!=mex) a[pr]=mex,st.push_back({mex,pr}),mex=rtp;
				if (rtp>=rmax){
					mex=rmax;
					rmax=rtp;
					break;
				}
			}
			f=!f;
		}
	}
//	for(int i=0;i<n;i++) cout<<a[i]<<" ";
	build(1,0,n-1);
//	cout<<1<<endl;
	for(int i=0;i<n;i++) if (a[i]!=-1) update(1,i,-1);
	int ppl=w,ppr=w;
	for(int i=1;i<st.size()-1;i++){
		ppl=min(ppl,st[i].second);
		ppr=max(ppr,st[i].second);
		for(int j=st[i].first+1;j<st[i+1].first;j++){
			int l=ppl,pmd=ppl+1,r=ppr-1;
			while(l<r){
				int mid=(l+r+1)/2;
				if(!query1(1,pmd,mid)) l=mid;
				else r=mid-1;
			}
			if(query1(1,pmd,l)==0) l++;
			a[l]=j;
			update(1,l,-1);
		}
	}
//	for(int i=0;i<n;i++) cout<<a[i]<<" ";
	for(int i=st[st.size()-1].first+1;i<n;i++){
		int l=0,r=n-1;
		while(l<r){
			int mid=(l+r+1)/2;
			if (!query1(1,0,mid)) l=mid;
			else r=mid-1;
		}
		if (query1(1,0,l)==0) l++;
		a[l]=i;
		update(1,l,-1);
	}
	vector<int>ans;
	for(int i=0;i<n;i++) ans.push_back(a[i]);
//	for(int i=0;i<n;i++) cout<<a[i]<<" ";
	return ans;
}
//1 0 3 2 4
