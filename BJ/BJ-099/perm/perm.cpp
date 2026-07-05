#include"perm.h"

void init(int c,int t){
	return;
}

std::vector<int> perm(int n){
	int p0=-1;
	std::vector<int> mex1(n,0),mex2(n,0),pos(n,-1),ans(n,-1);
	mex1[n-1]=n;
	mex2[0]=n;
	for(int i=n-2;i>=0;i--){
		mex1[i]=query(0,i);
		if(!mex1[i]){
			p0=i+1;
			break;
		}
	}
	if(p0==-1){
		p0=0;
	}
	pos[0]=p0;
	for(int i=p0;i>=1;i--){
		mex2[i]=query(i,n-1);
	}
	for(int i=p0+1;i<n;i++){
		if(mex1[i]!=mex1[i-1]){
			pos[mex1[i-1]]=i;
		}
	}
	for(int i=p0-1;i>=0;i--){
		if(mex2[i]!=mex2[i+1]){
			pos[mex2[i+1]]=i;
		}
	}
	for(int i=0;i<n;i++){
		if(pos[i]!=-1){
			ans[pos[i]]=i;
		}
	}
	int p1=-1,p2=n;
	int l,r;
	for(int i=p0-1;i>=0;i--){
		if(ans[i]==-1){
			p1=i;
			break;
		}
	}
	for(int i=p0+1;i<n;i++){
		if(ans[i]==-1){
			p2=i;
			break;
		}
	}
	for(int i=p1-1;i>=0;i--){
		if(ans[i]!=-1){
			l=ans[i];
			break;
		}
	}
	for(int i=p2+1;i<n;i++){
		if(ans[i]!=-1){
			r=ans[i];
			break;
		}
	}
	for(int i=0;i<n;i++){
		if(pos[i]==-1){
			if(p1>=0&&l<i){
				ans[p1--]=i;
				while(p1>=0&&ans[p1]!=-1){
					p1--;
				}
				for(int j=p1-1;j>=0;j--){
					if(ans[j]!=-1){
						l=ans[j];
						break;
					}
				}
			}
			else if(p2<n&&r<i){
				ans[p2++]=i;
				while(p2<n&&ans[p2]!=-1){
					p2++;
				}
				for(int j=p2+1;j<n;j++){
					if(ans[j]!=-1){
						r=ans[j];
						break;
					}
				}
			}
		}
	}
	return ans;
}
