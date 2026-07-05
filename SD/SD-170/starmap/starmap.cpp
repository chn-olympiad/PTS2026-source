#include "starmap.h"
int tc,T,p,pos[100001];
std::vector<int>ans;
bool v[100001],idt[100001];
void init(int c,int t){
	tc=c;
	T=t;
}
std::vector<int> perm(int n){
	ans.clear();
	for(int i=0;i<n;i++){
		v[i]=0;
		pos[i]=-1;
		idt[i]=0;
	}
	p=0;
	ans.resize(n);
	ans[n-1]=query(0,n-2);
	ans[0]=query(1,n-1);
	v[ans[0]]=1;
	v[ans[n-1]]=1;
	pos[ans[0]]=0;
	pos[ans[n-1]]=n-1;
	idt[0]=1;
	idt[n-1]=1;
	if(ans[0]==0&&ans[n-1]==1){
		for(int i=1;i<n-1;i++){
			ans[i]=i+1;
		}
		return ans;
	}
	if(!ans[0]){
		int mn=query(0,0),tmp=0;
		for(int i=1;i<n-2;i++){
			tmp=query(0,i);
			if(tmp>mn){
				ans[i]=mn;
				idt[i]=1;
				v[mn]=1;
				mn=tmp;
			}
		}
		if(tmp<ans[n-1]){
			ans[n-2]=tmp;
			idt[n-2]=1;
			v[tmp]=1;
		}
		for(int i=0;i<n-1;i++){
			if(!idt[i]){
				while(v[p])p++;
				ans[i]=p;
				v[p]=1;
			}
		}
	}else if(!ans[n-1]){
		int mn=query(n-1,n-1),tmp=0;
		for(int i=n-2;i>1;i--){
			tmp=query(i,n-1);
			if(tmp>mn){
				ans[i]=mn;
				idt[i]=1;
				v[mn]=1;
				mn=tmp;
			}
		}
		if(tmp<ans[0]){
			ans[1]=tmp;
			idt[1]=1;
			v[tmp]=1;
		}
		for(int i=0;i<n-1;i++){
			if(!idt[i]){
				while(v[p])p++;
				ans[i]=p;
				v[p]=1;
			}
		}
	}else{
		int l=0,r=n-1,p0=0;
		while(l<=r){
			int mid=(l+r)>>1;
			if(!query(l,mid)){
				l=mid+1;
			}else{
				p0=mid;
				r=mid-1;
			}
		}
		ans[p0]=0;
		pos[0]=p0;
		idt[p0]=1;
		v[0]=1;
		if(ans[0]*ans[n-1]==2){
			for(int i=0;i<n-1;i++){
				if(!idt[i]){
					while(v[p])p++;
					ans[i]=p;
					v[p]=1;
				}
			}
			return ans;
		}
		int mn=query(p0,n-1),tmp=0;
		for(int i=p0-1;i>1;i--){
			tmp=query(i,n-1);
			if(tmp>mn){
				ans[i]=mn;
				pos[mn]=i;
				idt[i]=1;
				v[mn]=1;
				mn=tmp;
			}
		}
		mn=query(0,p0);
		for(int i=p0+1;i<n-2;i++){
			tmp=query(0,i);
			if(tmp>mn){
				ans[i]=mn;
				pos[mn]=i;
				idt[i]=1;
				v[mn]=1;
				mn=tmp;
			}
		}
		for(;p<n;p++){
			if(v[p])continue;
			int l=n-1,r=0;
			for(int i=0;i<p;i++){
				if(pos[i]>=0){
					l=std::min(l,pos[i]);
					r=std::max(r,pos[i]);
				}
			}
			if(r<l)continue;
			if(l!=0||r!=n-1)tmp=query(l,r);
			if((l==0&&r==n-1)||tmp>p){
				for(int i=l;i<=r;i++){
					if(!idt[i]){
						ans[i]=p;
						idt[i]=1;
						v[p]=1;
						pos[p]=i;
						break;
					}
				}
			}else{
				tmp=query(0,r);
				if(tmp>p){
					r=l-1;
					l=0;
					while(l<=r){
						int mid=(l+r)>>1;
						if(query(mid,n-1)==p){
							pos[p]=mid;
							r=mid-1;
						}else{
							l=mid+1;
						}
					}
					if(pos[p]<=0)continue;
					pos[p]--;
					ans[pos[p]]=p;
					idt[pos[p]]=1;
					v[p]=1;
				}else{
					l=r+1;
					r=n-1;
					while(l<=r){
						int mid=(l+r)>>1;
						if(query(0,mid)==p){
							pos[p]=mid;
							l=mid+1;
						}else{
							r=mid-1;
						}
					}
					if(pos[p]<=0)continue;
					pos[p]++;
					ans[pos[p]]=p;
					idt[pos[p]]=1;
					v[p]=1;
				}
			}
		}
		p=0;
		for(int i=0;i<=n-1;i++){
			if(!idt[i]){
				while(v[p])p++;
				ans[i]=p;
				v[p]=1;
			}
		}
	}
	return ans;
}
