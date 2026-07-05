#include "perm.h"
#define int long long
int C,T;
int query (int l, int r) {
    return grader::query(l, r);
}
struct node{
	int l,r;
}d[30005];
void merge(int l,int r,node a){
	if(r<a.l||l>a.r||l>r) return;
	a.l=std::max(l,a.l),a.r=std::min(r,a.r);
}
void init(int c, int t) {
	C=c,T=t;
	return;
}
int pre[30005],st[30005],top,nxt[30005];
bool vis[30005];
std::vector<int> perm(int n) {
	std::vector<int>p(n);
	if(C<=3){
		int q[105][105],v[105]={0};
		for(int i=0;i<n;i++) d[i].l=0,d[i].r=n-1;
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				q[i][j]=query(i,j);
			}
		}
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				int x=q[i][j];
				if(d[x].l!=d[x].r) merge(0,i-1,d[x]),merge(j+1,n-1,d[x]);
				if(i&&q[i-1][j]!=x) d[x].l=d[x].r=i-1;
				if(j+1<n&&q[i][j+1]!=x) d[x].l=d[x].r=j+1;
			}
		}
		for(int i=0;i<n;i++){
			for(int j=d[i].l;j<=d[i].r;j++){
				v[i]|=(1<<j);
			}
		}
		for(int i=0;i<n;i++){
			int flag=0;
			for(int j=0;j<n;j++){
				if(!vis[j]&&(v[j]^(1<<i))==0){
					p[i]=j;
					flag=1;
					vis[j]=1;
					break;
				}
			}
			if(!flag){
				for(int j=0;j<n;j++){
					if(!vis[j]&&(v[j]&(1<<i))){
						p[i]=j;
						vis[j]=1;
						break;
					}
				}
			}
			for(int j=0;j<n;j++){
				if(v[j]&(1<<i)) v[j]^=(1<<i);
			}
		}
	}
	else if(C==9||C==10){
		memset(pre,0,sizeof(pre));
		int q[30005],w;
		for(int i=1;i<n;i++) d[i].l=1,d[i].r=n-1;
		d[0].l=d[0].r=0;
		for(int i=1;i<n;i++) q[i]=query(0,i);
		q[0]=1,q[n]=n;
		for(int i=1;i<n;i++){
			if(q[i-1]==1&&q[i]!=1){
				w=i;
				break;
			}
		}
		for(int i=w;i<=n;i++){
			int x=q[i-1],y=q[i];
			if(x!=y) d[x].l=d[x].r=i;
			if(d[y].l!=d[y].r) merge(i+1,n-1,d[y]);
		}
		int lst=n-1;
		p[0]=0;
		vis[0]=1;
		for(int i=n-1;i>=0;i--){
			if(d[i].l==d[i].r){
				p[d[i].l]=i;
				pre[lst]=d[i].l;
				vis[i]=1;
				lst=d[i].l;
			}
		}
		for(int i=1;i<n;i++) if(!vis[i]) st[++top]=i;
		for(int i=n-1;i;i=pre[i]){
			int t=pre[i];
			for(int j=t+1;j<i;j++){
				p[j]=st[top];
				vis[st[top--]]=1;
			}
		}
	}
	else if(C==11||C==12){
		int l=0,r=n-1,mid,ans=0;
		while(l<=r){
			mid=(l+r)>>1;
			if(query(0,mid)>0) r=mid-1,ans=mid;
			else l=mid+1;
		}
		int tl=0;
		for(int i=0;i<ans;i++) p[tl++]=n-1-i;
		for(int i=ans;i<n;i++) p[tl++]=i-ans;
	}
	else{
		memset(nxt,0,sizeof(nxt));
		int L,R,l=0,r=n-1,mid,ans;
		while(l<=r){
			mid=(l+r)>>1;
			if(query(0,mid)>0) ans=mid,r=mid-1;
			else l=mid+1;
		}
		L=R=ans;
		nxt[0]=1;
		for(int i=0;i<n;i++) d[i].l=0,d[i].r=n-1;
		d[0].l=d[0].r=ans;
		for(int i=1;i<n&&i;i=nxt[i]){
			int x=n,y;
			if(L&&query(0,R)>i){
				l=0,r=L-1;
				while(l<=r){
					mid=(l+r)>>1;
					x=query(mid,R);
					if(x>i) y=x,ans=mid,l=mid+1;
					else r=mid-1;
				}
				p[ans]=i;
				d[i].l=d[i].r=ans;
				L=std::min(L,ans);
			}
			else if(R!=n-1&&query(L,n-1)>i){
				l=R+1,r=n-1;
				while(l<=r){
					mid=(l+r)>>1;
					x=query(L,mid);
					if(x>i) y=x,ans=mid,r=mid-1;
					else l=mid+1;
				}

				p[ans]=i;
				d[i].l=d[i].r=ans;
				R=std::max(R,ans);
			}
			nxt[i]=y;
		}
		for(int i=n-1;i;i--) if(d[i].l!=d[i].r) st[++top]=i;
		for(int i=0;i<n;i=nxt[i]){
			int to=nxt[i];
			l=std::min(d[i].l,d[to].l),r=std::max(d[i].r,d[to].r);
			for(int j=l+1;j<r;j++){
				if(!p[j]&&j!=d[0].l) p[j]=st[top--];
			}
		}
	}
    return p;
}