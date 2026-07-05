#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n){
	int w=0,f[n+10];
	std::vector<int>q;
	for(int i=0;i<n;i++) f[i]=0,q.push_back(0);
	for(int i=0;i<n;i++)
		if(query(i,i)==1){w=i;break;}
	int j=w,ymy[n+10];
	for(int i=0;i<n;i++) ymy[i]=0;
	if(w==0){
		for(int i=n-2;i>=0;i--){
			int k=query(0,i);
			if(f[k]==0)	q[i+1]=k,f[k]=1;
			else{
				for(int j=k+1;j<n;j++)
					if(f[j]==0){q[i+1]=j,f[j]=1;break;}
			}
		}
	}
	else if(n<=100){
		while(j<n){
			int l=0,cnt=0;ymy[0]=1;
			for(int i=w-1;i>=0;i--){
				int k=query(i,j);
				l++,ymy[l]=k;
				if(ymy[l]!=ymy[l-1]&&q[i]==0&&f[ymy[l-1]]==0) q[i]=ymy[l-1],f[ymy[l-1]]=1;
			}
			j++;
			for(int kkk=ymy[l];kkk<n;kkk++)
				if(f[kkk]==0){q[j]=kkk,f[kkk]=1;break;}
			for(int i=0;i<n;i++)
				if(q[i]==0) cnt++;
			if(cnt==1) break;
		}
		for(int i=0;i<n;i++)
			if(q[i]==0&&i!=w)
				for(int kkk=1;kkk<=n;kkk++)
					if(f[kkk]==0){q[i]=kkk,f[kkk]=1;break;}
	}
	else{
		int j=w,ymy[n+10],l=0;
		for(int i=0;i<n;i++) ymy[i]=0;
		for(int i=w-1;i>=0&&j<n-1;i--){
			int k=query(i,j);
			l++,ymy[l]=k;
			if(ymy[l]==ymy[l-1]) j++,q[j]=k,f[k]=1,i++;
		}
		for(int i=j+1;i<n;i++) q[i]=ymy[l]+i-j-1,f[ymy[l]+i-j-1]=1;
		for(int i=w-1,ff=1;i>=0;i--){
			while(f[ff]==1) ff++;
			q[i]=ff,f[ff]=1;
		}
	}
	return q;
}
