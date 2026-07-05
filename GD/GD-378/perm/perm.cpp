#include "perm.h"
const int N=3e4+8;
int MAX(int x,int y){return x>y?x:y;}
int MIN(int x,int y){return x<y?x:y;}
int n;
std::vector<int> perm(int n){
	std::vector<int>ans(n);
	int id[N],num=0;
	for(int i=0;i<n;i++) id[i]=-1,ans[i]=-1;
	int lnum=n,rnum=-1;
	int nownum=0;
	int left=0;
	for(int now=0;now<n;now=num){
		int l,r;
		if(now){
			num=query(0,rnum);
			if(num>now) l=0,r=lnum-1;
			else l=rnum+1,r=n-1;
		}
		else l=0,r=n-1;
		while(l<r){
			int mid=(l+r)>>1;
			if(l+1==r){
				if(!now){
					if(query(r,r)) l=r;
					else r=l;
				}
				else if(r<lnum){
					if(query(r,rnum)<=now) r=l;
					else l=r;
				}
				else{
					if(query(lnum,l)<=now) l=r;
					else r=l;
				}
				break;
			}
			if(!now){
				if(query(l,mid)) r=mid;
				else l=mid+1;
				continue;
			}
			if(mid<lnum){
				num=query(mid,rnum);
				if(num<=now) r=mid-1;
				else l=mid;
			}
			else{
				num=query(lnum,mid);
				if(num<=now) l=mid+1;
				else r=mid;
			}
		} 
		id[now]=l;
		ans[l]=now;
		lnum=MIN(lnum,l);
		rnum=MAX(rnum,l);
		num=query(lnum,rnum);
		while(id[left]!=-1&&left<n) left++;
		nownum=left;
		for(int i=lnum;i<=rnum&&nownum<num;i++){
			if(ans[i]!=-1) continue;
			while(id[nownum]!=-1&&nownum<num) nownum++;
			if(nownum>=num) break;
			ans[i]=nownum;
			id[nownum]=i;
			nownum++;
		}
	}
	return ans;
}
void init(int c,int t){return;}
