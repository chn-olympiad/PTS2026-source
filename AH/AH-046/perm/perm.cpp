#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define N 30005
inline int read(){
	int a=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		a=a*10+c-'0';
		c=getchar();
	}
	return a*f;
}
int cid;
void init(int c,int t){
	cid=c;
}
int s1[N],s2[N];
struct node{
	int l,r,id;
}a[N];
int ans[N];
bool cmp(node a,node b){
	if(a.r-a.l!=b.r-b.l)
		return a.r-a.l<b.r-b.l;
	return a.l<b.l;
}
struct pnode{
	int l,r,mi;
}tr[N*4];
void push(int u){
	tr[u].mi=min(tr[u*2].mi,tr[u*2+1].mi);	
}
void build(int u,int l,int r){
	tr[u].l=l,tr[u].r=r;
	if(l==r){
		tr[u].mi=l;
		return;
	}
	int mid=(l+r)/2;
	build(u*2,l,mid);
	build(u*2+1,mid+1,r);
	push(u);
}
void sig(int u,int k,int add){
	int l=tr[u].l,r=tr[u].r;
	if(l==r){
		tr[u].mi=add;
		return;
	}
	int mid=(l+r)/2;
	if(k<=mid)sig(u*2,k,add);
	else sig(u*2+1,k,add);
	push(u);
}
int ask(int u,int al,int ar){
	int l=tr[u].l,r=tr[u].r;
	if(al<=l&&r<=ar)
		return tr[u].mi;
	int ans=INT_MAX;
	int mid=(l+r)/2;
	if(al<=mid)
		ans=min(ans,ask(u*2,al,ar));
	if(mid<ar)
		ans=min(ans,ask(u*2+1,al,ar));
	return ans;
}
std::vector<int> perm(int n){
	vector<int>ls;ls.clear();
	build(1,1,n);
	for(int i=1;i<=n;i++)a[i-1].id=i-1,a[i-1].l=1,a[i-1].r=n;
	if(cid<=3){
		for(int i=1;i<=n;i++){
			s1[i]=query(0,i-1);
			s2[i]=query(i-1,n-1);
		}
		for(int i=1;i<=n;i++){
			if(s1[i]==s1[i-1])continue;
			a[s1[i-1]].l=a[s1[i-1]].r=i;
			for(int j=s1[i-1]+1;j<s1[i];j++)
				a[j].r=min(a[j].r,i-1);
		}
		for(int i=n;i>=1;i--){
			if(s2[i]==s2[i+1])continue;
			a[s2[i+1]].l=a[s2[i+1]].r=i;
			for(int j=s2[i+1]+1;j<s2[i];j++)
				a[j].l=max(a[j].l,i+1);
		}
	}else
	if(cid==9||cid==10){
		for(int i=1;i<=n;i++)
			s1[i]=query(0,i-1);
		for(int i=1;i<=n;i++){
			if(s1[i]==s1[i-1])continue;
			a[s1[i-1]].l=a[s1[i-1]].r=i;
			for(int j=s1[i-1]+1;j<s1[i];j++)
				a[j].r=min(a[j].r,i-1);
		}
	}else
	if(cid==11||cid==12){
		for(int i=1;i<=n;i++)
			s2[i]=query(i-1,n-1);
		int l=0,r=0;
		for(int i=n;i>=1;i--)
			if(s2[i]!=s2[i+1]){l=r=i;break;}
		a[0].l=a[0].r=l;
		for(int i=1;i<n;i++)
			if(s2[l]==i)
				a[i].l=a[i].r=l-1,l--;
			else a[i].l=a[i].r=r+1,r++;
	 }else{
		for(int i=1;i<=n;i++){
			s1[i]=query(0,i-1);
			s2[i]=query(i-1,n-1);
		}
		for(int i=1;i<=n;i++){
			if(s1[i]==s1[i-1])continue;
			a[s1[i-1]].l=a[s1[i-1]].r=i;
			for(int j=s1[i-1]+1;j<s1[i];j++)
				a[j].r=min(a[j].r,i-1);
		}
		for(int i=n;i>=1;i--){
			if(s2[i]==s2[i+1])continue;
			a[s2[i+1]].l=a[s2[i+1]].r=i;
			for(int j=s2[i+1]+1;j<s2[i];j++)
				a[j].l=max(a[j].l,i+1);
		}
	 }
	sort(a,a+n,cmp);
	for(int i=0;i<n;i++){
		int k=ask(1,a[i].l,a[i].r);
		ans[k]=a[i].id,sig(1,k,INT_MAX);
	}
	for(int i=1;i<=n;i++)ls.push_back(ans[i]);
	return ls;
}