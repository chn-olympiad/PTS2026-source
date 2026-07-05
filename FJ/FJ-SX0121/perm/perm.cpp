//#include "perm.h"
#include<bits/stdc++.h>

using namespace std;
const int MAXN=3e4+4;


int sure[MAXN];
int log_(int k){	return k? 0 :log_(k>>1);}
void init(int c, int t) {
	for(int i=0;i<MAXN;i++)	sure[i]=-1;
    return;
}
#define q(a,b) max(a-1,b-1)
vector<int> perm(int n) {
	vector<int>	ans(n);
	
	int pos_0=0,pre=log_(n),inter=0,k=0,now_it=0,flag=0;
	
	for(int i=pre;i>=0;i--){
		inter=now_it+(1<<i);
		
		if(inter>n)	continue;
		if(inter==n){	pos_0=n;	continue;}
		
		k=q(1,inter);
		if(k)	pos_0=inter,flag=k;
		else now_it=inter;
	}
    
    int lt,rt;
    int now_dir=(flag>1),now_side=1,now_find=1,inter_find,futher_find;
    
    while(lt>1||rt<n){
		if(lt==1){
			inter_find=q(lt,rt+1);
			if(inter_find>now_find)	sure[rt+1]=now_find;
			now_find=inter_find;
		}
		else if(rt==n){
			inter_find=q(lt-1,rt);
			if(inter_find>now_find)	sure[lt-1]=now_find;
			now_find=inter_find;
		}
		else if(lt==2&&rt==n-1){
			futher_find=q(lt,rt+1);
			if(futher_find==now_find)	sure[rt+1]=now_find,sure[lt-1]=futher_find;
			else sure[rt+1]=futher_find,sure[lt-1]=now_find;
			break;
		}
		
		inter_find=q(lt-1,rt+1);
		
		if(inter_find<=now_find)	lt--,rt++;
		else{
			futher_find=q(lt,rt+1);
			
			if(futher_find>now_find){
				sure[rt+1]=now_find;
				rt++;
				if(futher_find<inter_find)	sure[lt-1]=futher_find;
				lt--;
			}
			else{
				sure[lt-1]=now_find;
				lt--;
				if(futher_find<inter_find)	sure[rt+1]=futher_find;
				rt++;
			}
			now_find=inter_find;
		}
	}
	
	
}
