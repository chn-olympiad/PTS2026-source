#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T,a[30005],p,q,leq,riq,inleq,inriq;
void init(int c,int t){
	C=c;
	T=t;
	return;
}
std::vector<int>perm(int n){
	vector<int>re;
	for(int i=0;i<n;i++){
		a[i]=-1;
	}
	if(C==9||C==10){
		p=1;
		q=1;
		a[0]=0;
		for(int i=1;i<n;i++){
			int x=query(0,i);
			if(x!=p){
				a[i]=p;
				p++;
//				cerr<<i<<"p="<<p<<endl<<"x="<<x<<endl;
				for(int j=q;j<i;j++,q++){
					if(p==x){
						break;
					}
					if(a[j]==-1){
						a[j]=p;
						p++;
					}
				}
			}
		}
		for(int i=0;i<n;i++){
//			cerr<<i<<"="<<a[i]<<endl;
			re.push_back(a[i]);
		}
		return re;
	}else if(C==11||C==12){
	int le=0,ri=n-1,an;
	while(le<=ri){
		int mi=(le+ri)>>1;
		int x=query(0,mi);
		if(x>0){
			an=mi;
			ri=mi-1;
		}else{
			le=mi+1;
		}
	}
	a[an]=0;
	p=1;
	q=1;
	inleq=inriq=leq=riq=an;
	for(int i=1;i<n;i++){
		if(q>i){
			continue;
		}
		int x=query(0,riq);
		if(x>i){
			le=leq-1,ri=leq-1,an=0;
			int laan=n;
			while(le<=ri){
				int mi=(le+ri)>>1;
				int y=query(mi,riq);
				if(y>i){
					if(y<laan){
						laan=y;
					}
					an=mi;
					le=mi+1;
				}else{
					ri=mi-1;
				}
			}
			a[an]=i;
			q=x=laan;
			p=i+1;
			leq=an;
			for(int j=inriq;j<riq;j++,inriq++){
				if(p==x){
					break;
				}
				if(a[j]==-1){
					a[j]=p;
					p++;
				}
			}
			for(int j=inleq;j>=leq;j--,inriq--){
				if(p==x){
					break;
				}
				if(a[j]==-1){
					a[j]=p;
					p++;
				}
			}
		}else{
			le=riq+1,ri=riq+1,an=n-1;
			int laan=n;
			while(le<=ri){
				int mi=(le+ri)>>1;
				int y=query(leq,mi);
				if(y>i){
					if(y<laan){
						laan=y;
					}
					an=mi;
					ri=mi-1;
				}else{
					le=mi+1;
				}
			}
			a[an]=i;
			q=x=laan;
			p=i+1;
			riq=an;
			for(int j=inriq;j<riq;j++,inriq++){
				if(p==x){
					break;
				}
				if(a[j]==-1){
					a[j]=p;
					p++;
				}
			}
			for(int j=inleq;j>=leq;j--,inriq--){
				if(p==x){
					break;
				}
				if(a[j]==-1){
					a[j]=p;
					p++;
				}
			}
		}
	}
	for(int i=0;i<n;i++){
//		cerr<<i<<"="<<a[i]<<endl;
		re.push_back(a[i]);
	}
	return re;
	}
	int le=0,ri=n-1,an;
	while(le<=ri){
		int mi=(le+ri)>>1;
		int x=query(0,mi);
		if(x>0){
			an=mi;
			ri=mi-1;
		}else{
			le=mi+1;
		}
	}
	a[an]=0;
	p=1;
	q=1;
	inleq=inriq=leq=riq=an;
	for(int i=1;i<n;i++){
		if(q>i){
			continue;
		}
		int x=query(0,riq);
		if(x>i){
			le=0,ri=leq-1,an=0;
			int laan=n;
			while(le<=ri){
				int mi=(le+ri)>>1;
				int y=query(mi,riq);
				if(y>i){
					if(y<laan){
						laan=y;
					}
					an=mi;
					le=mi+1;
				}else{
					ri=mi-1;
				}
			}
			a[an]=i;
			q=x=laan;
			p=i+1;
			leq=an;
			for(int j=inriq;j<riq;j++,inriq++){
				if(p==x){
					break;
				}
				if(a[j]==-1){
					a[j]=p;
					p++;
				}
			}
			for(int j=inleq;j>=leq;j--,inriq--){
				if(p==x){
					break;
				}
				if(a[j]==-1){
					a[j]=p;
					p++;
				}
			}
		}else{
			le=riq+1,ri=n-1,an=n-1;
			int laan=n;
			while(le<=ri){
				int mi=(le+ri)>>1;
				int y=query(leq,mi);
				if(y>i){
					if(y<laan){
						laan=y;
					}
					an=mi;
					ri=mi-1;
				}else{
					le=mi+1;
				}
			}
			a[an]=i;
			q=x=laan;
			p=i+1;
			riq=an;
			for(int j=inriq;j<riq;j++,inriq++){
				if(p==x){
					break;
				}
				if(a[j]==-1){
					a[j]=p;
					p++;
				}
			}
			for(int j=inleq;j>=leq;j--,inriq--){
				if(p==x){
					break;
				}
				if(a[j]==-1){
					a[j]=p;
					p++;
				}
			}
		}
	}
	for(int i=0;i<n;i++){
//		cerr<<i<<"="<<a[i]<<endl;
		re.push_back(a[i]);
	}
	return re;
}
//TeamA$2026SX_Day2*AC~
