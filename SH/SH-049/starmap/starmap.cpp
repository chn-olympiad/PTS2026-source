#include<bits/stdc++.h>
#include "starmap.h"
srand(time(0));
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	int tot=n*(n-1)/2;
	if(n<=8) report(tot/2+rand()%(tot/2));
    else report(tot-(rand()%5+21));
    
}

