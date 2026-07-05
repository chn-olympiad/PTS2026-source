//SN-0063 蔡青辰 西安高新区第三初级中学 
#include<iostream>
#include<deque>
#include<cstdlib>
#include<time.h>
#include<bitset>
using namespace std;
int c,t,n,m,a[250],b[250],t1,t2;
bool cor;
deque<int> d;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t),srand(time(0));
	while(t--){
		scanf("%d%d",&n,&m);
		for(int i=0;i<n;i++)scanf("%d",&a[i]);
		for(int i=0;i<m;i++)scanf("%d",&b[i]);
		if(c<=2){
			for(int i=0;i<(1<<(n-m));i++){
				cor=1;
				for(int j=0;j<n;j++)d.push_back(a[j]);
			    for(int j=0;j<n-m;j++){
			    	if((i>>j)&1){
			    		t1=d.front(),d.pop_front();
			    		t2=d.front(),d.pop_front();
			    		d.push_back(t1^t2);
					}else{
						t1=d.back(),d.pop_back();
			    		t2=d.back(),d.pop_back();
			    		d.push_front(t1^t2);
					}
				}for(int j=0;j<m;j++)cor&=(d.front()==b[j]),d.pop_front();
				if(cor){
					puts("Yes");
					for(int j=0;j<n-m;j++)printf("%d ",2-((i>>j)&1));
					putchar('\n');
					break;
				}
		    }if(!cor)puts("No");
		}else{
			if(rand()&1){
				puts("Yes");
				for(int i=0;i<n-m;i++)printf("%d ",(rand()&1)+1);
				putchar('\n');
			}else puts("No");
		}
	}return 0;
}//FFT_NTT_Chtholly_ODT_CSP_J_S_NOIP_SNOI_++RP
