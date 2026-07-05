#include "starmap.h"

void init(int c, int t) {
    return;
}
std::vector<int> tmp; 
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v)
{
	long long d=1ll*n*(n-1)/2;
    report(d);tmp.clear();
    	for(int i=1;i<=k;i++) tmp.push_back(i);
    for(int i=1;i<=p-1;i++)
    {
    	invert(tmp);
	}
}