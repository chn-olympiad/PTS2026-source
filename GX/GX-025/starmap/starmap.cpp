#include "starmap.h"
void init(int c, int t){
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v){
    report(std::max((n*(n+1)/2-m)/(k*(k+1)/2)*(k*(k+1)/2)+m,(n*(n+1)/2)/(k*(k+1)/2)*(k*(k+1)/2)-m));
}