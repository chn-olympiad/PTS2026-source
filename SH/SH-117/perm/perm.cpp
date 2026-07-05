#include"perm.h"
#include<vector>
//#include<fstream>
//std::ofstream fout("perm.out");
using vi=std::vector<int>;
int op,T;
void init(int c,int t){
	op=c,T=t;
}
vi perm(int n){
	vi ans(n,-1);
	int lf=0,ri=n-1,x=n;
	if(op!=9&&op!=10){
		while(lf<ri){
			int mid=(lf+ri)/2,y=query(0,mid);
			if(y) ri=mid,x=y;
			else lf=mid+1;
			//fout<<mid<<' '<<x<<' '<<y<<'\n';
		}
	}
	ans[lf]=0;
	int pr=1,nwl=lf,nwr=lf;
	if(op==11||op==12){
		bool b;
		if(x>1) b=1;
		else{
			b=0;
			x=query(lf,n-1);
		}
		//fout<<b<<' '<<x<<'\n';
		while(nwl>0&&nwr<n-1){
			if(b){
				while(pr<x) ans[--nwl]=pr++;
				if(nwl>0) x=query(nwl,n-1);
			}
			else{
				while(pr<x) ans[++nwr]=pr++;
				if(nwr<n-1) x=query(0,nwr);
			}
			b=!b;
		}
		if(b) while(nwl--) ans[nwl]=pr++;
		else while(++nwr<n) ans[nwr]=pr++;
		//if(pr!=n) throw pr;
		return ans;
	}
	while(nwl>0||nwr<n-1){
		if(!nwl||nwr<n-1&&query(0,nwr)==pr){
			do{
				//if(nwr>=n) throw nwr;
				int x=query(nwl,nwr);
				//fout<<pr<<' '<<nwl<<' '<<nwr<<' '<<x<<'\n';
				if(x>pr){
					for(int j=nwr;pr<x;--j){
						if(ans[j]<0) ans[j]=pr++;
					}
					break;
				}
				++nwr;
			}while(1);
		}
		else{
			do{
				//if(nwl<0) throw nwl;
				int x=query(nwl,nwr);
				//fout<<pr<<' '<<nwl<<' '<<nwr<<' '<<x<<'\n';
				if(x>pr){
					for(int j=nwl;pr<x;++j){
						if(ans[j]<0) ans[j]=pr++;
					}
					break;
				}
				--nwl;
			}while(1);
		}
	}
	/*if(pr!=n) throw pr;
	for(int i=0;i<n;++i){
		fout<<ans[i]<<' ';
		if(ans[i]<0) throw i;
	}
	fout<<'\n'<<lf;*/
	return ans;
}