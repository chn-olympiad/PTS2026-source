#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    srand(time(0));
    int pp=min(p,n*(n+1)/2);
    pp=min(pp,(random())%(n*(n+1)/2));
    report(pp);
    for(int i=1;i<=random()%p;i++){
    	int a=random()%n;
    	int b=random()%n;
    	invert(std::vector<int>{1=min(a,b),max(a,b)});
	}
}
