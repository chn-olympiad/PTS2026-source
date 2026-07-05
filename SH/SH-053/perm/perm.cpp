#include "perm.h"
#include<bits/stdc++.h>
int Gc;
void init(int c, int t) {
	Gc=c;
    return;
}
std::vector<int> perm(int n) {
	std::vector<int>ans;
	std::vector<int>lpos;
	std::vector<int>xt;
	//printf("%d %d",Gc,n);
	if(Gc>=1 and Gc<=3){
		int MEX[11][11];
		std::bitset<11>vis;
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				MEX[i][j]=query(i,j);
			}
		}
		for(int i=0;i<n;i++){
			ans.push_back(i);
		}
		do{
			bool flag=true;
			/*printf("\n");
			for(int i=0;i<n;i++)printf("%d ",ans[i]);
			printf("\n");*/
			for(int i=0;i<n and flag;i++){
				for(int j=0;j<n;j++)vis[j]=0;
				for(int j=i,mexnum=0;j<n and flag;j++){
					//printf("%d ",mexnum);
					vis[ans[j]]=1;
					while(vis[mexnum])mexnum++;
					if(mexnum!=MEX[i][j])flag=false;
				}
				//printf("\n");
			}
			if(flag){return ans;}
		}while(std::next_permutation(ans.begin(),ans.end()));
		return ans;
	}
	else{
		for(int i=0;i<n;i++)ans.push_back(-1),lpos.push_back(0),xt.push_back(i+1);
		int l,r;
		if(query(0,n/2-1)>0){
			l=1,r=n/2;
			while(l<r){
				int mid=(l+r)>>1;
				if(query(0,mid-1)==0)l=mid+1;
				else r=mid;
			}
		}
		else{
			l=n/2+1,r=n;
			while(l<r){
				int mid=(l+r+1)>>1;
				if(query(mid-1,n-1)==0)r=mid-1;
				else l=mid;
			}
		}
		lpos[0]=l;
		for(int num=1;num<n;num++){
			if(query(0,r-1)>num){
				int ql=1,qr=l;
				while(ql<qr){
					int mid=(ql+qr+1)>>1;
					//printf("<%d %d>",mid-1,r-1);
					if(query(mid-1,r-1)>num)ql=mid;
					else qr=mid-1;
					//printf("<%d %d>",mid-1,r-1);
				}
				lpos[num]=ql;
				l=ql;
			}
			else{
				int ql=r,qr=n;
				while(ql<qr){
					int mid=(ql+qr)>>1;
					//printf("<%d %d>",l-1,mid-1);
					if(query(l-1,mid-1)>num)qr=mid;
					else ql=mid+1;
					//printf("<%d %d>",l-1,mid-1);
				}
				lpos[num]=ql;
				r=qr;
			}
			//printf("%d\n",num);
		}
		//printf("%d\n",lpos[0]);
		for(int i=0;i<n;i++){
			//printf("%d ",lpos[i]);
			for(;ans[lpos[i]-1]!=-1;){
				int tepxt=xt[lpos[i]];
				xt[lpos[i]]=xt[xt[lpos[i]]];
				lpos[i]=tepxt;
			}
			ans[lpos[i]-1]=i;
		}
		//printf("\n");
		return ans;
	}
	return std::vector<int>{2,4,0,9,8,6,5,3,1};
}
