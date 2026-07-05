#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	int ans=m;
	std::vector<int> a[504];
	int sll=0;
	int z=1;
	for(int i=1;i<=n;i++){
		z*=2;
	}
	int s[24],d[24][24];
	for(int i=0;i<m;i++){
		d[u[i]][v[i]]=1;
		d[v[i]][u[i]]=1;
	}
	int pd=1;
	while(pd){
		pd=0;
		for(int i=1;i<z;i++){
			int sl=0;
			for(int j=0;j<n;j++){
				if(((i>>j)&1)==1)sl++;
			}
			if(sl!=k)continue;
			sl=0;
			for(int j=0;j<n;j++){
				if(((i>>j)&1)==1){
					sl++;
					s[sl]=j+1;
				}
			}
			int sl1=0,sl2=0;
			for(int j=1;j<=sl;j++){
				for(int k=j+1;k<=sl;k++){
					if(d[s[j]][s[k]]==1)sl1++;
					else sl2++;
				}
			}
			if(sl1<sl2){
				pd=1;
				for(int j=1;j<=sl;j++){
					for(int k=j+1;k<=sl;k++){
						if(d[s[j]][s[k]]==1)d[s[j]][s[k]]=0,d[s[k]][s[j]]=0,ans--;
						else d[s[j]][s[k]]=1,d[s[k]][s[j]]=1,ans++;
					}
				}
				sll++;
				for(int j=1;j<=sl;j++){
					a[sll].push_back(s[j]);
				}
			}
		}
	}
	report(ans);
	for(int i=1;i<=sll;i++){
		invert(a[i]);
	}
	return;
}
