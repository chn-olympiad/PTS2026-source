#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
inline int read(){
    int x=0,f=1;
    char c=getchar();
    while(x<'0'||x>'9'){
        c=getchar();
    }
    while(x>='0'&&x<='9'){
        x=(x<<1)+(x<<3)+(c^48);
        c=getchar();
    }
    return x*f;
}
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {

    return;
}
