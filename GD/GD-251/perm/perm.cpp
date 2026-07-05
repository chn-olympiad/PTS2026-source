#include "perm.h"
#include<set>
using namespace std;
const int N=3e4;
void init(int c,int t){
    return ;
}
std::vector<int> perm(int n){
	int L=0,R=n-1;
	int posl,posr;
	int ans[N+5];
	while(L+1<R){
		int mid=L+R>>1;
		if(query(L,mid)!=0)
			R=mid;
		else L=mid;
	}
	if(query(L,L))
		posl=posr=L;
	else posl=posr=R;
	bool op=(query(0,posl)==1);
	int las=1;
	set<int> s;
	while(posl>0||posr<n-1){
		if(op){
			int tmp=query(posl,n-1);
			for(int i=posr+1;i<=n-1;++i){
				int val;
				if(i==n-1)
					val=tmp;
				else val=query(posl,i);
				if(val!=las){
					ans[i]=las;
					for(int i=las+1;i<=val-1;++i){
						ans[*s.begin()]=i;
						s.erase(*s.begin());
					}
				}
				else s.insert(i);
				las=val;
				if(val==tmp){
					posr=i;
					break;
				}
			}
		}
		else{
			int tmp=query(0,posr);
			for(int i=posl-1;i>=0;--i){
				int val;
				if(i==0)
					val=tmp;
				else val=query(i,posr);
				if(val!=las){
					ans[i]=las;
					for(int i=las+1;i<=val-1;++i){
						ans[*s.begin()]=i;
						s.erase(*s.begin());
					}
				}
				else s.insert(i);
				las=val;
				if(val==tmp){
					posl=i;
					break;
				}
			}
		}
		op^=1;
	}
	vector<int> res;
	for(int i=0;i<=n-1;++i)
		res.emplace_back(ans[i]);
	return res;
}