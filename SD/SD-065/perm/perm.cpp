#include "perm.h"
void init(int c,int t){
	return ;
}
std::vector<int> perm(int n){
	int l=0,r=n-1,get[30005]={0},ans[30005]={0},vis[30005]={0},p[30005]={0},tl,tr;
	for(int i=0;i<n;i++){
		if(vis[i]){
			continue;
		}
		if(i==0){
			l=0,r=n-1;
			while(l<=r){
				int mid=(l+r)>>1;
				if(query(l,mid)!=0){
					if(l==mid){
						vis[0]=1;
						get[0]=1;
						ans[l]=-1;
						tl=l,tr=l;
						break;
					}
					r=mid;
				}
				else{
					l=mid+1;
				}
			}
		}
		else{
			int w=query(tl,tr);
			if(w>i){
				int op=i;
				for(int j=tl+1;j<tr;j++){
					if(!ans[j]){
						if(op>=w){
							break;
						}
						ans[j]=op;
						vis[op]=1;
						get[op]=1;
						op++;
					}
				}
				for(int j=i;j<w;j++){
					vis[j]=1;
				}
				continue;
			}
			else if(tl!=0&&query(tl-1,tr)>i){
				tl--;
				ans[tl]=i;
				get[i]=1;
				vis[i]=1;
			}
			else if(tr!=n-1&&query(tl,tr+1)>i){
				tr++;
				ans[tr]=i;
				get[i]=1;
				vis[i]=1;
			}
			else if(query(0,tr)>i){
				int l=0,r=tl;
				while(1){
					int mid=(l+r)>>1;
					int op=query(mid,tr);
					if(op>i&&(p[mid+1]==-i||mid+1==tl)){
						ans[mid]=i;
						get[i]=1;
						tl=mid;
						vis[i]=1;
						break;
					}
					if(op==i&&p[mid-1]==i){
						ans[mid-1]=i;
						get[i]=1;
						tl=mid-1;
						vis[i]=1;
						break;
					}
					if(op==i){
						r=mid-1;
						p[mid]=-i;
					}
					else{
						l=mid+1;
						p[mid]=i;
					}
				} 
			}
			else{
				int l=tr,r=n-1;
				while(1){
					int mid=(l+r)>>1;
					int op=query(tl,mid);
					if(op>i&&(p[mid-1]==-i||mid-1==tr)){
						ans[mid]=i;
						get[i]=1;
						tr=mid;
						vis[i]=1;
						break;
					}
					if(op==i&&p[mid+1]==i){
						ans[mid+1]=i;
						get[i]=1;
						tr=mid+1;
						vis[i]=1;
						break;
					}
					if(op==i){
						l=mid+1;
						p[mid]=-i;
					}
					else{
						r=mid-1;
						p[mid]=i;
					}
				} 
			}
		}
	}
	std::vector<int> qwq;
	int j=1;
	for(int i=0;i<n;i++){
		if(ans[i]!=0){
			qwq.push_back(std::max(0,ans[i]));
			if(ans[i]==-1){
				ans[i]=0;
			}
		}
		else{
			while(get[j]){
				j++;
			}
			qwq.push_back(j);
			ans[i]=j;
			j++;
		}
	}
	return qwq;
}
