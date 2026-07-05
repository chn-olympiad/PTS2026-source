#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> ans;
    std::vector<bool> f;
    int l=0,r=0;
    for(int i=0;i<n;i++){
		ans.push_back(-1);
		f.push_back(0);
		if(query(i,i)==1){
			ans[i]=0;
			l=r=i;
		}
	}
	f[0]=1;
    for(int i=1;i<n;i++){
		if(f[i]) continue;
		int op=query(l,r);
		if(op>i){
			int cnt=i;
			for(int j=l;j<=r;j++){
				if(ans[j]==-1){
					if(cnt<op){
						ans[j]=cnt;
						f[cnt]=1;
						cnt++;
					}else{
						break;
					}
				}else{
					continue;
				}
			}
		}else{
			int opl=query(0,r);
			if(opl>i){
				int ql=0,qr=l;
				while(ql<qr){
					int mid=(ql+qr+1)>>1;
					if(query(mid,r)<=i){
						qr=mid-1;
					}else{
						ql=mid;
					}
				}
				ans[ql]=i;
				l=ql;
			}else{
				int ql=r,qr=n-1;
				while(ql<qr){
					int mid=(ql+qr)>>1;
					if(query(l,mid)<=i){
						ql=mid+1;
					}else{
						qr=mid;
					}
				}
				ans[qr]=i;
				r=qr;
			}
		}
	}
    return ans;
}

