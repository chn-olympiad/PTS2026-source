//GZ-014 贵阳市南明区李端棻中学 姜铭灿 
#include "starmap.h"
using namespace std;


void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    report(n * (n - 1) / 2 - ((m ^ k * p) & 1));
    for(int i = p; i >= 0; i--)
	    invert(vector<int>{(rand() % n + n) % n, ((rand() % n + n) % n + 12) % n});
}











// 这又是些啥? QAQ 

