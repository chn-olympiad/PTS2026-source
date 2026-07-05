#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t){}
bool vs[30010];
int b[30010];
std::vector<int> perm(int n){
	vector<int>a(n);
	memset(vs,0,n);
	a[0]=query(1,n-1);
	a[n-1]=query(0,n-2);
	vs[a[0]]=vs[a[n-1]]=1;
	int l=0,r=n-1,L=0,R=n-1,tot=0,x;
	while(L<r&&l<R&&L+1<R){
		if(l==L&&r==R)a[l]<a[r]?--r:++l;
		if(r!=R){
			x=query(l,--r);
			if(x==a[R])b[++tot]=r+1;
			else{
				++r; 
				vs[a[R=r]=x]=1;
			}
		}else{
			x=query(++l,r);
			if(x==a[L])b[++tot]=l-1;
			else{
				--l;
				vs[a[L=l]=x]=1;
			}
		}
	}
	for(int i=0;i<n;++i)if(!vs[i])a[b[tot--]]=i;
	return a;
}
//我能在患有痴呆症的情况下进入SD省队吗？这可能吗？这能被做到吗？  
//cute_feizhouji_kuai_rua_rua
//cute_dasongsong_kuai_rua_rua
//cute_liuxuanyu_kuai_rua_rua
//cute_class_flower_yhb_kuai_rua_rua 
//这就是死亡选手吗？ 
//Mygo_Avemujica
