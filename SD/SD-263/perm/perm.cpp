#include "perm.h"

void init(int c,int t){
	return;
}
int a[30005],b[30005],lf[30005],rf[30005],INFF=0x3f3f3f3f,ltot,rtot;
std::vector<int> perm(int n){
	int i,j,k,zl,llst=INFF,rlst=INFF,lx,rx,lxv,rxv,bv;
	ltot=0;rtot=0;
	for(i=0;i<=n;i++){
		a[i]=INFF;
		b[i]=0;
	}
	for(i=2;i<=n;i++){
		lx=query(i-1,n-1);//i~n
		if(lx!=llst){
			a[i-1]=lx;llst=lx;b[lx]=1;
			ltot++;lf[ltot]=i-1;
			if(lx==0){break;}
		}
	}
	zl=i-1;
	if(zl==n){a[n]=0;ltot++;lf[ltot]=n;}
	for(i=n-1;i>=1;i--){
		if(i+1<=zl){break;}
		rx=query(0,i-1);//1~i
		if(rx!=rlst){
			a[i+1]=rx;rlst=rx;b[rx]=1;
			rtot++;rf[rtot]=i+1;
			if(rx==0){break;}
		}
	}
	i=ltot;j=rtot;llst=zl;rlst=zl;bv=0;//rtot=0 => ???
	while(lf[i]==zl){i--;}
	while(rf[j]==zl){j--;}
	while(i>0&&j>0){
		lx=lf[i];lxv=a[lx];
		rx=rf[j];rxv=a[rx];
		if(lxv<rxv){
			for(k=llst-1;k>=lx+1;k--){
				while(b[bv]){bv++;}
				if(a[k]==INFF){a[k]=bv;b[bv]=1;bv++;}
				if(bv>=n+1){/*printf("???");*/return std::vector<int>{0};}
			}
			//printf("l:%d+1~%d-1 ",lx,llst);
			llst=lx;
			i--;
		}
		else{
			for(k=rlst+1;k<=rx-1;k++){
				while(b[bv]){bv++;}
				if(a[k]==INFF){a[k]=bv;b[bv]=1;bv++;}
				if(bv>=n+1){/*printf("???");*/return std::vector<int>{0};}
			}
			//printf("r:%d+1~%d-1 ",rlst,rx);
			rlst=rx;
			j--;
		}
		//printf("i=%d,llst=%d,j=%d,rlst=%d\n",i,llst,j,rlst);
	}
	if(i<=0){
		for(k=rlst+1;k<=n;k++){
			while(b[bv]){bv++;}
			if(a[k]==INFF){a[k]=bv;b[bv]=1;bv++;}
			if(bv>=n+1){/*printf("???");*/return std::vector<int>{0};}
		}
	}
	if(j<=0){
		for(k=llst-1;k>=1;k--){
			while(b[bv]){bv++;}
			if(a[k]==INFF){a[k]=bv;b[bv]=1;bv++;}
			if(bv>=n+1){/*printf("???");*/return std::vector<int>{0};}
		}
	}
	std::vector<int> vans;
	vans.clear();
	for(i=1;i<=n;i++){
		vans.push_back(a[i]);
	}
	/*
	printf("a:");
	for(i=1;i<=n;i++){
		printf("%d ",a[i]);
	}
	printf("\nb:");
	for(i=0;i<=n-1;i++){
		if(b[i]!=1){printf("%d ",i);}
	}
	printf("\n");
	*/
	return vans;
}

/*
01342,01432
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
g++ grader.cpp template_perm.cpp -o perm -std=gnu++14 -O2 -static

*/
