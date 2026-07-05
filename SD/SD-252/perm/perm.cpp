#include "perm.h"
int fg1=0;
void init(int c,int t){
	fg1=c;
    return;
}
std::vector<int> perm(int n){
	if(fg1==11||fg1==12){
		int llll=0,rrrr=n-1,mid;
		while(llll<rrrr){
			mid=llll+rrrr>>1;
			if(query(llll,mid))rrrr=mid;
			else llll=mid+1;
		}
		std::vector<int> aans;
		for(int i=1;i<=n;i++)aans.push_back(-1);
		aans[rrrr]=0;
		int lll=rrrr,rrr=rrrr,dell;
		while(lll>0||rrr<n-1){
			dell=rrr-lll+1;
			if(lll>0){
				if(query(lll-1,rrr)==dell+1){
					lll--;
					aans[lll]=dell;
					continue;
				}
			}
			if(rrr<n-1){
//				if(query(lll,rrr+1)==dell+1){
					rrr++;
					aans[rrr]=dell;
					continue;
//				}
			}
		}
		return aans;
	}
//	if(n<=10){
		std::vector<int> anss,px;
		for(int i=1;i<=n;i++)anss.push_back(-1),px.push_back(1);
		int nw=0,nw2=0,ll=n-1,rr=0;
		for(int i=0;i<n;i++){
			nw=query(i,i);
			if(nw){
				anss[i]=0;
				rr=i;
				px[0]=0;
				break;
			}
		}
		for(int i=rr-1;i>=0;i--){
			nw2=query(i,rr);
			if(nw2>1){
				anss[i]=1;
				px[1]=0;
				ll=i;
				break;
			}
		}
		for(int i=rr+1,nw3;i<n;i++){
			nw3=query(rr,i);
			if(nw3>1){
				anss[i]=1;
				nw2=nw3;
				px[1]=0;
				ll=rr;
				rr=i;
				break;
			}
		}
		for(int i=ll+1,j=2;i<rr&&j<nw2;i++,j++)anss[i]=j,px[j]=0;
		int fg;
		while(ll>0||rr<n-1){
			fg=0;
			for(int i=ll-1;i>=0;i--){
				int nx=query(i,rr);
				if(nx!=nw2){
					anss[i]=nw2;
					px[nw2]=0;
					for(int k=i+1,j=nw2+1;j<nx&&k<rr;k++){
						if(anss[k]==-1)anss[k]=j,px[j]=0,j++;
					}
					nw2=nx;
					ll=i;
					fg=1;
					break;
				}
			}
			if(fg)continue;
			for(int i=rr+1;i<n;i++){
				int nx=query(ll,i);
				if(nx!=nw2){
					anss[i]=nw2;
					px[nw2]=0;
					for(int k=i-1,j=nw2+1;j<nx&&k>ll;k--){
						if(anss[k]==-1)anss[k]=j,px[j]=0,j++;
					}
					nw2=nx;
					rr=i;
					break;
				}
			}
		}
		for(int i=0,j=0;i<n;){
			while(px[j]==0&&j<n)j++;
			while(anss[i]!=-1&&i<n)i++;
			if(i>=n||j>=n)break;
			anss[i]=j;
			px[j]=0;
			i++,j++;
		}
		return anss;
//	}
}
