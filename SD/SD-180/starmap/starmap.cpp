#include<iostream>
using namespace std;
struct node{
	int lc,rc,v,tag;
};
int n,q,pos,root,a[100005];
node nums[400005];
void maketree(int &now,int l,int r){
	now=++pos;
	if(l==r){
		nums[now].v=a[l];
		return ;
	}
	int mid=(l+r)/2;
	maketree(nums[now].lc,l,mid);
	maketree(nums[now].rc,mid+1,r);
	nums[now].v=nums[nums[now].lc].v+nums[nums[now].rc].v;
}
void pushdown(int now,int l,int r){
	int mid=(l+r)/2;
	nums[nums[now].lc].v+=(mid-l+1)*nums[now].tag,nums[nums[now].rc].v+=(r-mid)*nums[now].tag,nums[nums[now].lc].tag+=nums[now].tag,nums[nums[now].rc].tag+=nums[now].tag,nums[now].tag=0;
}
void edit(int now,int l,int r,int x,int y)
{
	if(x<=l&&y>=r){
		nums[now].v+=(r-l+1),nums[now].tag++;
		return ;
	}
	pushdown(now,l,r);
	int mid=(l+r)/2;
	if(x<=mid){
		edit(nums[now].lc,l,mid,x,y);
	}
	if(y>=mid+1){
		edit(nums[now].rc,mid+1,r,x,y);
	}
	nums[now].v=nums[nums[now].lc].v+nums[nums[now].rc].v;
}
int query(int now,int l,int r,int x,int y)
{
	if(x<=l&&y>=r){
		return nums[now].v;
	}
	pushdown(now,l,r);
	int mid=(l+r)/2,total=0;
	if(x<=mid){
		total+=query(nums[now].lc,l,mid,x,y);
	}
	if(y>=mid+1){
		total+=query(nums[now].rc,mid+1,r,x,y);
	}
	nums[now].v=nums[nums[now].lc].v+nums[nums[now].rc].v;
	return total;
}
int main()
{
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	cin>>n>>q;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	maketree(root,1,n);
	while(q--){
		int opt,l,r;
		cin>>opt>>l>>r;
		if(opt==0){
			edit(root,1,n,l,r);
		}
		else{
			cout<<query(root,1,n,l,r)<<endl;
		}
	}
	return 0;
}
